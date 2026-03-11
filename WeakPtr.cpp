#ifndef SOFTACADEMY_WEAK_PTR_HPP
#define SOFTACADEMY_WEAK_PTR_HPP

#include <cstddef>

namespace softacademy {

template <typename T> class SharedPtr;

namespace detail {
struct ControlBlock {
    ControlBlock(): strong_count(0), weak_count(0) {}
    ~ControlBlock() {}

    int strong_count;
    int weak_count;
};

}

template <typename T>
class WeakPtr {
public:
    WeakPtr() : m_ptr(nullptr), m_control(nullptr) noexcept {}
    WeakPtr(const SharedPtr<T>& sp): m_ptr(sp->m_ptr), m_control(sp->m_control) noexcept {
        m_control->weak_count++;
    }

    WeakPtr(const WeakPtr& other) : m_ptr(other.m_ptr), m_control(other.m_control) noexcept {
        m_control->weak_count++;
    }
    WeakPtr(WeakPtr&& other) : m_ptr(other.m_ptr), m_control(other.m_control) noexcept{
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    WeakPtr& operator=(const WeakPtr& other) noexcept {
        if (this != &other) {
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            m_control->weak_count++;
        }
        return *this;

    }
    WeakPtr& operator=(WeakPtr&& other) noexcept {
        if (this != &other) {
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            other.m_ptr = nullptr;
            other.m_control = nullptr;
        }
        return *this;
    }
    WeakPtr& operator=(const SharedPtr<T>& sp) noexcept {
        m_ptr = sp.m_ptr;
        m_control = sp.m_control;
        m_control->weak_count++;
    }

    ~WeakPtr() {
        m_control->weak_count--;
        if(m_control->weak_count == 0 && m_cotrol->strong_count == 0) {
            delete m_control;
        }
    }

    std::size_t use_count() const noexcept {
        return m_control->weak_count;
    }
    bool expired() const noexcept {
        if(m_control->strong_count == 0) {
            return true;
        }
        return false;
    }

    SharedPtr<T> lock() const noexcept {
        if(m_control->strong_count == 0) {
            return SharedPtr<T>(nullptr);
        }
        return SharedPtr<T>(*this);
    }

    void reset() noexcept {
        m_control->weak_count--;
        if (m_control->weak_count == 0 && m_cotrol->strong_count == 0) {
            delete m_control;
        }
        m_ptr = nullptr;
        m_control = nullptr;
    }
    void swap(WeakPtr& other) noexcept {
        T* tmp = other.m_ptr;
        detail::ControlBlock* ctmp = other.m_control;

        other.m_ptr = m_ptr;
        other.m_control = m_control;

        m_ptr = tmp;
        m_control = ctmp;

        tmp = nullptr;
        ctmp = nullptr;
    }

private:
    T* m_ptr;
    detail::ControlBlock* m_control;

    friend class SharedPtr<T>;
};

} // namespace softacademy

#endif                                                                                                                              
