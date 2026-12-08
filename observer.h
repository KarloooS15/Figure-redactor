#pragma once

class Container;

class Observer{
public:
    virtual ~Observer() = default;
    virtual void stateUpdated(const Container& state) = 0;
};