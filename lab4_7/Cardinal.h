#pragma once

#include <stdexcept>

class Cardinal {
private:
    int omegaCount;
    int finitePart;

public:
    Cardinal() {
        omegaCount = 0;
        finitePart = 0;
    }

    Cardinal(int omegaCount, int finitePart) {
        if (omegaCount < 0 or finitePart < 0) {
            throw std::invalid_argument("Negative cardinal");
        }

        this->omegaCount = omegaCount;
        this->finitePart = finitePart;
    }

    Cardinal(const Cardinal& other) {
        omegaCount = other.omegaCount;
        finitePart = other.finitePart;
    }

    int GetOmegaCount() const {
        return omegaCount;
    }

    int GetFinitePart() const {
        return finitePart;
    }

    bool IsFinite() const {
        return omegaCount == 0;
    }



    Cardinal operator+(const Cardinal& other) const {
        return Cardinal(omegaCount + other.omegaCount, finitePart + other.finitePart);
    }

    Cardinal operator-(const Cardinal& other) const {
        if (*this < other) {
            throw std::invalid_argument("Negative cardinal result");
        }

        return Cardinal(omegaCount - other.omegaCount, finitePart - other.finitePart);
    }

    bool operator==(const Cardinal& other) const {
        return omegaCount == other.omegaCount and finitePart == other.finitePart;
    }

    bool operator!=(const Cardinal& other) const {
        return !(*this == other);
    }

    bool operator<(const Cardinal& other) const {
        if (omegaCount != other.omegaCount) {
            return omegaCount < other.omegaCount;
        }

        return finitePart < other.finitePart;
    }

    bool operator>(const Cardinal& other) const {
        return other < *this;
    }

    bool operator<=(const Cardinal& other) const {
        return (*this < other) or (*this == other);
    }

    bool operator>=(const Cardinal& other) const {
        return (*this > other) or (*this == other);
    }
};