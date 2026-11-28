// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

//allowlistpolicy - stores the programs that are allowed to run
AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs) {
    //for each name in programs, programs_.insert(name)
    // sets use insert to add elements to the set
}

//evaluate - allow if the program is on the list, otherwise deny
Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
    //if programs_.count(req.program) > 0, return Decision::allow("'<program>' is on the allowlist", name())
    // otherwise return Decision::deny("'<program>' is not on the allowlist", name())
    //(the reason text is up to me as long as it is not empty, the e2e tests only compare the kind and the policy name)
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns)
    : patterns_(std::move(patterns)) {}

//evaluate - deny if the full command line contains any forbidden pattern, otherwise allow
Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    // TODO: search req.command_line() for each pattern.
    //line = req.command_line() (the program and args joined by spaces)
    //for each pattern in patterns_:
    // if the pattern is empty, skip it (every string contains the empty string)
    // if line.find(pattern) != std::string::npos, return Decision::deny("command contains forbidden pattern \"<pattern>\"", name())
    //if no pattern matched, return Decision::allow("no forbidden pattern found", name())
    //(find returns the position of the first match, or std::string::npos when there is none, so 0 means "found at the start")
}

//confirmpolicy - stores the programs that need the user to say yes first
ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs) {
    // for each name in programs, programs_.insert(name)
}

//evaluate - ask if the program is on the list, otherwise allow
Decision ConfirmPolicy::evaluate(const CommandRequest& req) {
    //  TODO: Decision::ask(...) for listed programs, Decision::allow(...) otherwise.
    //if programs_.count(req.program) > 0, return Decision::ask("'<program>' needs confirmation", name())
    //otherwise return Decision::allow("'<program>' does not need confirmation", name())
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

//evaluate - allow at most max_ requests in any window_ seconds, using a queue of allowed times
Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
    // TODO: drop timestamps that left the window, then decide.
    //(req is not needed, every request counts the same)
    //now = clock_.now_seconds()
    //while times_ is not empty and now - times_.front() >= window_, times_.pop() (that request has left the window)
    //(always check empty() before front(), front() on an empty queue is undefined behavior)
    //(the front is always the oldest allowed time, so once the front is inside the window every later time is too)
    //(after the pops, times_.size() is exactly the number of allowed requests still inside the window)
    //if times_.size() >= max_ (this also covers max_ == 0):
    //return Decision::deny("rate limit: <max_> commands per <window_> s", name()) and do not push now
    //otherwise times_.push(now) and return Decision::allow("under the rate limit", name())
    /*
    Original givens:
    (void)req;
    (void)max_;
    (void)window_;
    (void)clock_;
    return Decision::deny("not implemented", name());
    */
}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
