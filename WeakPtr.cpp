ifndef SOFTACADEMY_WEAK_PTR_HPP
#define SOFTACADEMY_WEAK_PTR_HPP

#include <cstddef>

namespace softacademy {

template <typename T> class SharedPtr;

template <typename T>
class WeakPtr {
public:
    WeakPtr() : m_ptr(nullptr), m_control(nullptr) noexcept {}

    WeakPtr(const SharedPtr<T>& sp) noexcept : m_ptr(sp.m_ptr), m_control(sp.m_control) {
        if (m_control) {
            m_control->weak_count++;
        }
    }

    WeakPtr(const WeakPtr& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control) {
        if (m_control) {
            m_control->weak_count++;
        }
    }

    WeakPtr(WeakPtr&& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control) {
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    WeakPtr& operator=(const WeakPtr& other) noexcept {
        if (this != &other) {
            if (m_control) {
                m_control->weak_count--;
                if (m_control->weak_count == 0 && m_control->strong_count == 0) {
                    delete m_control;
                }
            }

            m_ptr = other.m_ptr;
            m_control = other.m_control;
            if (m_control) {
                m_control->weak_count++;
            }
        }
        return *this;
    }

    WeakPtr& operator=(WeakPtr&& other) noexcept {
        if (this != &other) {
            if (m_control) {
                m_control->weak_count--;
                if (m_control->weak_count == 0 && m_control->strong_count == 0) {
                    delete m_control;
                }
            }
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            other.m_ptr = nullptr;
            other.m_control = nullptr;
        }
        return *this;
    }

    WeakPtr& operator=(const SharedPtr<T>& sp) noexcept {
        if (m_control) {
            m_control->weak_count--;
            if (m_control->weak_count == 0 && m_control->strong_count == 0) {
                delete m_control;
            }
        }
        m_ptr = sp.m_ptr;
        m_control = sp.m_control;
        if (m_control) {
            m_control->weak_count++;
        }
        return *this;
    }

    ~WeakPtr() {
        if (m_control) {
            m_control->weak_count--;
            if (m_control->weak_count == 0 && m_control->strong_count == 0) {
                delete m_control;
            }
        }
    }

    std::size_t use_count() const noexcept {
        return m_control ? m_control->strong_count : 0;
    }

    bool expired() const noexcept {
        return !m_control || m_control->strong_count == 0;
    }

    SharedPtr<T> lock() const noexcept {
        return expired() ? SharedPtr<T>(nullptr) : SharedPtr<T>(m_ptr, m_control);
    }

    void reset() noexcept {
        if (m_control) {
            m_control->weak_count--;
            if (m_control->weak_count == 0 && m_control->strong_count == 0) {
                delete m_control;
            }
        }
        m_ptr = nullptr;
        m_control = nullptr;
    }

    void swap(WeakPtr& other) noexcept {
        T* tmp_ptr = m_ptr;
        auto* tmp_ctrl = m_control;

        m_ptr = other.m_ptr;
        m_control = other.m_control;

        other.m_ptr = tmp_ptr;
        other.m_control = tmp_ctrl;
    }

private:
    T* m_ptr;
    detail::ControlBlock* m_control;

    friend class SharedPtr<T>;
};

} // namespace softacademy

#endif
                                                                                                                          
