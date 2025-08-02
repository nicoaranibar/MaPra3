#include "tabu_search.h"
#include <iostream>

bool TabuSearch::is_tabu_add(int i) {
    return tabu_list[i].duration > iteration && 
           tabu_list[i].direction == 1;
}

bool TabuSearch::is_tabu_remove(int i) {
    return tabu_list[i].duration > iteration && 
           tabu_list[i].direction == -1;
}

void TabuSearch::push_tabu_add(int i) {
    tabu_list[i].direction = 1;
    tabu_list[i].duration = iteration + tabu_duration +1;
}

void TabuSearch::push_tabu_remove(int i) {
    tabu_list[i].direction = -1;
    tabu_list[i].duration = iteration + tabu_duration +1;
}


bool TabuSearch::add() {
    int best_idx = -1;
    double best_value = -1;

    for (int i = 0; i < values.size(); ++i) {
        if (is_tabu_add(i)) continue;
        if (current_solution[i] == 1) continue;
        if (weights[i] + cur_weight > capacity) continue;
        if (values[i] > best_value || 
            (values[i] == best_value && weights[i] < weights[best_idx])) {
            best_value = values[i];
            best_idx = i;
        }
    }
    if (best_idx == -1) return false;
    current_solution[best_idx] = 1;
    cur_weight += weights[best_idx];
    cur_value += values[best_idx];
    if (iteration != 0) { // Not storing in tabu list for the first iteration
        push_tabu_remove(best_idx);
    }
   
    return true;
}

void TabuSearch::clear() {
    int worst_idx = -1;
    double worst_value = 1e25;

    for (int i = 0; i < values.size(); ++i) {
        if (is_tabu_remove(i)) continue;
        if (current_solution[i] == 0) continue;
        if (values[i] < worst_value ||
            (values[i] == worst_value && weights[i] > weights[worst_idx])) {
            worst_value = values[i];
            worst_idx = i;
        }
    }

    if (worst_idx == -1) return;
    current_solution[worst_idx] = 0;
    cur_weight -= weights[worst_idx];
    cur_value -= values[worst_idx];
    push_tabu_add(worst_idx);
}

void TabuSearch::update_best() {
    if (cur_value > best_value) {
        best_value = cur_value;
        best_solution = current_solution;
    }
}

// Constructor
TabuSearch::TabuSearch(std::vector<int> v, std::vector<int> w, 
                       int cap, int td) : values(v), weights(w), 
                       capacity(cap), tabu_duration(td) {
    best_solution.resize(values.size(), 0);
    current_solution.resize(values.size(), 0);
    tabu_list.resize(values.size());
}

// Algorithm
void TabuSearch::run(int max_iter, int m) {
    while (add()); // First solution (greedy)
    update_best();
    if (m != 0) {
        std::cout << "Initial solution: \n";
        std::cout << "Items chosen: " ;
        for (int i = 0; i < current_solution.size(); ++i) {
           if (current_solution[i] == 1) {
                std::cout << i + 1<< " ";
            }
        }
        std::cout << "\n \n";
    }

    for (iteration = 1; iteration <= max_iter; ++iteration) {
        if (!add())
            clear();
        else
            update_best();
        
        if (m != 0 && iteration % m == 0) {
            std::cout << "Iteration: " << iteration  << "\n";
            std::cout << "Current value: " << cur_value << "\n";
            std::cout << "Current weight: " << cur_weight << "\n";
            std::cout << "Items chosen: " ;
            for (int i = 0; i < current_solution.size(); ++i) {
                if (current_solution[i] == 1) {
                    std::cout << i +1<< " ";
                }
            }
            std::cout << "\n \n";
        }
    }

    std::cout << "Best value: " << best_value << "\n";
    std::cout << "Items chosen: " ;
    for (int i = 0; i < best_solution.size(); ++i) {
        if (best_solution[i] == 1) {
            std::cout << i + 1<< " ";
        }
    }
    std::cout << "\n";

    
}

void TabuSearch::print_values() const {
    std::cout << "Values: ";
    for (int i = 0; i < values.size(); ++i) {
        std::cout << values[i] << " ";
    }
    std::cout << "\n";    
}