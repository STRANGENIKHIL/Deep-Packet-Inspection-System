#pragma once

#if defined(__has_include) && __has_include(<optional>)
#include <optional>
#else
#include <utility>
#include <stdexcept>

namespace std {
    struct nullopt_t {
        struct init {};
        constexpr explicit nullopt_t(init) {}
    };
    constexpr nullopt_t nullopt{nullopt_t::init{}};

    template<typename T>
    class optional {
    public:
        optional() : has_value_(false) {}
        optional(nullopt_t) : has_value_(false) {}
        optional(const T& value) : has_value_(true), value_(value) {}
        optional(T&& value) : has_value_(true), value_(std::move(value)) {}
        
        optional(const optional& other) : has_value_(other.has_value_) {
            if (has_value_) value_ = other.value_;
        }
        optional(optional&& other) noexcept : has_value_(other.has_value_) {
            if (has_value_) value_ = std::move(other.value_);
        }
        
        optional& operator=(nullopt_t) {
            has_value_ = false;
            return *this;
        }
        optional& operator=(const T& value) {
            has_value_ = true;
            value_ = value;
            return *this;
        }
        optional& operator=(T&& value) {
            has_value_ = true;
            value_ = std::move(value);
            return *this;
        }
        optional& operator=(const optional& other) {
            if (this != &other) {
                has_value_ = other.has_value_;
                if (has_value_) value_ = other.value_;
            }
            return *this;
        }
        optional& operator=(optional&& other) noexcept {
            if (this != &other) {
                has_value_ = other.has_value_;
                if (has_value_) value_ = std::move(other.value_);
            }
            return *this;
        }
        
        constexpr const T* operator->() const { return &value_; }
        constexpr T* operator->() { return &value_; }
        constexpr const T& operator*() const& { return value_; }
        constexpr T& operator*()& { return value_; }
        
        constexpr explicit operator bool() const noexcept { return has_value_; }
        constexpr bool has_value() const noexcept { return has_value_; }
        
        constexpr const T& value() const& {
            if (!has_value_) throw std::runtime_error("bad optional access");
            return value_;
        }
        constexpr T& value()& {
            if (!has_value_) throw std::runtime_error("bad optional access");
            return value_;
        }
        
        template<typename U>
        constexpr T value_or(U&& default_value) const& {
            return has_value_ ? value_ : static_cast<T>(std::forward<U>(default_value));
        }
        
    private:
        bool has_value_;
        T value_;
    };
}
#endif
