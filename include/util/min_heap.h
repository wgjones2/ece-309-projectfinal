// include/util/min_heap.h
//
// YOU IMPLEMENT (this whole file; it is a template, so the code lives in the
// header). Spec §4.1.
//
// A binary MIN-heap stored in an array (a std::vector), plus top_k(), which
// uses a size-k min-heap to pick the k largest items in O(n log k).
//
// Rules for this file:
//   * Write sift-up and sift-down yourself.
//   * Do NOT use std::priority_queue, std::make_heap / push_heap / pop_heap /
//     sort_heap, std::sort / stable_sort / partial_sort / nth_element, or
//     std::set / multiset / map / multimap (full list: spec §7.3).
//   * std::vector is fine as the storage array; std::swap, std::reverse and
//     std::pair are fine too.
//
// `Less` is a "less-than" function object, exactly like the one std::sort
// takes: less(a, b) is true when a should come before b. The heap keeps the
// SMALLEST element (by less) at the top.

#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T, typename Less = std::less<T>>
class MinHeap {
public:
    explicit MinHeap(Less less = Less()) : less_(std::move(less)) {}

    //push - adds a value to the heap, o(log n)
    void push(T value) {
        //add the value to the end of data_ (use std::move so big strings are not copied)
        //call sift_up on the last index (data_.size() - 1) to move it into the right place
    }

    //top - returns the smallest element without removing it, o(1)
    const T& top() const {
        //if the heap is empty then throw std::out_of_range
        //else, return the root, data_[0]
    }

    //pop - removes and returns the smallest element, o(log n)
    T pop() {
        //if the heap is empty, throw std::out_of_range
        //save the root in a local variable (T result = std::move(data_[0]))
        //if there is only one element, pop_back and return result
        //otherwise move the last element into index 0, then pop_back
        //(moving the last element keeps the tree complete, the only spot that can now break the heap order is the root)
        //call sift_down on index 0 to move the new root into the right place
        //return result
    }

    std::size_t size() const noexcept { return data_.size(); }
    bool        empty() const noexcept { return data_.empty(); }
    void        clear() noexcept { data_.clear(); }

private:
// Helper functions for maintaining the heap property
    //data_ stores the tree level by level: the root is data_[0], the children of index i are 2i+1 and 2i+2, its parent is (i - 1) / 2
    //heap property: every element is not bigger (by less_) than its children, so the smallest is always at data_[0]
    //sift_up - moves the element at index i up while it is smaller than its parent
    void sift_up(std::size_t i) {
        //while i is not 0 (the root has no parent, and (0 - 1) / 2 would wrap around):
        // parent = (i - 1) / 2
        // if less_(data_[i], data_[parent]) is true, std::swap them and set i = parent
        // otherwise stop, the element is in the right place
    }

    //sift_down - moves the element at index i down while one of its children is smaller than it
    void sift_down(std::size_t i) {
        //loop until the element is in the right place:
        // left = 2 * i + 1 and right = 2 * i + 2
        // if left >= data_.size(), stop (i has no children)
        // smaller = left
        // if right < data_.size() and less_(data_[right], data_[left]) is true, smaller = right
        // if less_(data_[smaller], data_[i]) is true then std::swap them and set i = smaller
        // otherwise stop - the element is in the right place
        //(always swap with the smaller child, swapping with the bigger one would put it above a smaller value)
    }

    std::vector<T> data_;
    Less           less_;
};

//top_k - returns the k largest items, largest first, keeping a min-heap of at most k items, o(n log k)
template <typename T, typename Less = std::less<T>>
std::vector<T> top_k(const std::vector<T>& items, std::size_t k, Less less = Less()) {
    //if k is 0 or items is empty, return an empty vector right away (before anything calls heap.top())
    //make the heap with the same comparator: MinHeap<T, Less> heap(less);
    //(the heap always holds the best k items seen so far, and its top is the worst of those k)
    //for each item in items:
    // if heap.size() < k, push the item
    // else if less(heap.top(), item) is true (the worst kept item is worse than this one), pop the top and push the item
    // otherwise skip the item
    //make an empty result vector
    //while the heap is not empty, push_back(heap.pop()) into result (they come out smallest first)
    //std::reverse the result so the largest is first
    //return result
}
