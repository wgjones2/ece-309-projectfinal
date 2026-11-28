// src/policy/policy_chain.cpp — YOU IMPLEMENT. Spec §5.3.

#include "policy/policy_chain.h"

#include <utility>

//add - adds a child policy to the end of the chain, returns false for nullptr
bool PolicyChain::add(std::unique_ptr<Policy> child) {
    //if child is nullptr, return false and add nothing
    //otherwise children_.push_back(std::move(child)) (a unique_ptr can only be moved, not copied)
    //return true
}

std::size_t PolicyChain::size() const noexcept { return children_.size(); }

//evaluate - runs the children in order: the first deny stops the chain, otherwise the first ask wins, otherwise allow
Decision PolicyChain::evaluate(const CommandRequest& req) {
    //if children_ is empty, return Decision::deny("empty chain denies by default", name())
    //make a Decision first_ask and a bool found_ask = false
    //for each child in children_ (use const auto& so the unique_ptr is not copied):
    // decision = child->evaluate(req)
    // (a child can be another PolicyChain, its evaluate already returns the leaf's decision, so nothing special is needed)
    // if decision.kind == Decision::Kind::Deny, return decision right away (later children are not evaluated)
    // if decision.kind == Decision::Kind::Ask and found_ask is false, first_ask = decision and found_ask = true
    //after the loop:
    //(reaching here means no child said deny)
    // if found_ask is rtue, return first_ask unchanged.
    // otherwise every child allowed, so return Decision::allow("every policy allowed it", name())
}
