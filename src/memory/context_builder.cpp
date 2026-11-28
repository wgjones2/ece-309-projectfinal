// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"
// Given function setup:
//select_context - picks which messages to send so the total tokens fit in the budget
ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
    //Step 1: first add up the tokens of every item into total
    //(total is a std::size_t, it always equals the tokens of the items still kept, every drop lowers it)
    //step 2: then find the index where the recent (protected) items start
    // if keep_recent >= items.size(), every item is recent, so recent_start = 0
    // else recent_start = items.size() - keep_recent
    // (check this first, the unsigned subrtaction would wrap around to a huge number)
    //step 3: make a vector<bool> keep(items.size(), true) so every item starts as kept
    //step 4: if total <= budget, skip step 5 (everything is kept)
    //Step 5: otherwise drop items using the heap
    // make a MinHeap<std::pair<int, std::size_t>> heap
    // for each index i from 0 to items.size() - 1:
    //  the item is protected if its role is Role::System, or it is pinned, or i >= recent_start
    //  if it is not protected, push (drop_rank(items[i].role), i) onto the heap
    //  (protected items never go on the heap, so they can never be dropped)
    // (pairs compare the rank first, then the index, so the lowest rank comes out first, and the oldest among equal ranks)
    // while total is greater than budget and the heap is not empty:
    //  pop the top pair
    //  set keep[that index] = false
    //  subtract that item's tokens from total
    // (if the heap runs out while total is still over budget, only protected items are left and they are all kept)
    //step 6: build the plan
    // make a ContextPlan plan (its keep vector starts empty)
    // removed voids for pseudo - will not build yet
    // for each index i from 0 to items.size() - 1, if keep[i] is true, push_back i into plan.keep (this keeps them ascending)
    // plan.total_tokens = total
    // plan.over_budget = (total > budget)
    //return the plan
}
