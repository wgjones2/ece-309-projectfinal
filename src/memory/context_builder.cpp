// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

// Given function setup:
//select_context - picks which messages to send so the total tokens fit in the budget
ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
    //set initial values for recent_start and total tokens
    std::size_t recent_start = 0;
    std::size_t total = 0;
    //Step 1: first add up the tokens of every item into total
    for (const auto& item : items) { //for each item, add its tokens to total
        total += item.tokens;
    }
    //Step 2: then find the index where the recent (protected) items start
    // if keep_recent is less than items.size(), calculate recent_start
    if ((keep_recent <= items.size())) {
        recent_start = items.size() - keep_recent;
    }
    //step 3: make a vector<bool> keep(items.size(), true) so every item starts as kept
    std::vector<bool> keep(items.size(), true); //every item starts as kept 
    //step 4: if total is over budget, start considering dropping non-protected items
    if (total > budget) { //check if we are over budget and need to consider dropping items
        MinHeap<std::pair<int, std::size_t>> heap; // min-heap to store non-protected items by their drop rank and index
        //go through all items and push non-protected ones onto the heap
        for (std::size_t i = 0;  i < items.size(); ++i) {
            bool protected_item = (items[i].role == Role::System) || items[i].pinned || (i >= recent_start);
            //Step 5: otherwise drop items using the heap
            if (!protected_item) { //if the item is not protected
                heap.push({drop_rank(items[i].role), i}); // push it onto the heap
            }
        }
        //keep dropping until under budget or no more non-protected items are left
        while (total > budget && !heap.empty()) {
            std::pair<int, std::size_t> victim = heap.pop(); //next item to drop
			std::size_t idx = victim.second; //original index of the dropped item
            keep[idx] = false; //mark the item as not kept
            total =  total - items[idx].tokens; //subtract the tokens of the dropped item from the total
        }
    }

    //step 6: build the ContextPlan based on the keep vector
    ContextPlan plan;
    for (std::size_t i = 0; i < items.size(); ++i) { //for each item, if it is kept, add its index to plan.keep
        if (keep[i]) {
            plan.keep.push_back(i);
        }
    }

    //set the total tokens and over budget flag in the plan
    plan.total_tokens = total;
    plan.over_budget = (total > budget);
    //return the final context plan
    return plan;


}
