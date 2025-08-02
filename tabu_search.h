#ifndef TABU_SEARCH_H
#define TABU_SEARCH_H

#include <vector>
#include <iostream>

struct TabuEntry {
    int direction =0;
    int duration = 0;
};


class TabuSearch {
private:
    std::vector<int> values;
    std::vector<int> weights;
    int capacity;


    int iteration = 0;
    int max_iter;

    std::vector<int> best_solution;
    std::vector<int> current_solution;
    int cur_value = 0, cur_weight = 0;
    int best_value = 0;

    int tabu_duration;
    std::vector<TabuEntry> tabu_list;
    

    // Helper methods
    bool is_tabu_add(int i); // Check if an item is in the add tabu list
    bool is_tabu_remove(int i); // Check if an item is in the remove tabu list
    void push_tabu_add(int i); // Add an item to the tabu list (+1)
    void push_tabu_remove(int i); // Add an item to the tabu list (-1)

    bool add(); // Add best possible item to solution
    void clear(); // Remove worst possible item from solution

    void update_best(); // Update the best solution found so far


public:
    // Constructor
    TabuSearch(std::vector<int> v, std::vector<int> w, 
               int cap, int td);
    
    // Algorithm
    void run(int max_iter, int m);

    // for debugging
    void print_values() const;
};

#endif // TABU_SEARCH_H