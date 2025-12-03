#pragma once
#include "../pch.hpp"
#include "../utils/common.hpp"

class Output
{
public:
    long long output;

    Output() {};
    Output(long long v) : output(v) {}
    Output(bool b) : output(b) {}
    // Output(std::string var) : output() {}
    Output(const Output &o) : output(o.output) {}

    Output operator-() const;
    Output operator!() const;
    Output operator+(const Output &rhs) const;
    Output operator-(const Output &rhs) const;
    Output operator*(const Output &rhs) const;
    Output operator/(const Output &rhs) const;
    Output ___mod___(const Output &rhs) const;
    Output ___and___(const Output &rhs) const;
    Output ___or___(const Output &rhs) const;
    Output operator==(const Output &rhs) const;
    Output operator!=(const Output &rhs) const;
    std::strong_ordering operator<=>(const Output &rhs) const;
};
