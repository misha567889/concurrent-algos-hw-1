#pragma once

class SizedArray {
public:
    int operator[](int i) const {
        return data[i];
    };

    int& operator[](int i) {
        return data[i];
    }

    SizedArray(int n) : data(new int[n]), n(n) {}

    SizedArray(const SizedArray&) = delete;
    SizedArray& operator=(const SizedArray&) = delete;

    SizedArray(SizedArray&& other) noexcept : data(other.data), n(other.n) {
        other.data = nullptr;
        other.n = 0;
    }

    SizedArray& operator=(SizedArray&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            n = other.n;
            other.data = nullptr;
            other.n = 0;
        }
        return *this;
    }

    ~SizedArray() {
        delete[] data;
    }

    unsigned size() const { return n; }
private:
    int* data;
    int n;
};

void seqQuicksort(SizedArray& a, int l, int r);

void parQuicksort(SizedArray& a, int l, int r);
