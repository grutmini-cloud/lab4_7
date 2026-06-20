#pragma once

#include "Cardinal.h"

template<class T>
class Generator {
public:
    virtual T GetNext() = 0;

    virtual T Get(const Cardinal& index) = 0;

    virtual bool HasNext() const = 0;

    virtual ~Generator() {}
};