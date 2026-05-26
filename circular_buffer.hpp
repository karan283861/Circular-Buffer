#pragma once

#include <memory>
#include <exception>
#include <stdexcept>

template <typename T>
class CircularBuffer
{
	size_t capacity_{};
	size_t size_{};
	std::unique_ptr<T[]> data_{};
	size_t back_index_{};

public:
	CircularBuffer(size_t Capacity) : capacity_(Capacity), data_(std::make_unique<T[]>(Capacity))
	{
	}

	template <typename U>
	void PushBack(U &&t)
	{
		data_[back_index_] = std::forward<U>(t);
		back_index_ = (back_index_ + 1) % capacity_;
		if (size_ < capacity_)
		{
			size_++;
		}
	}

	T &At(size_t index) const
	{
		if (index >= size_)
		{
			throw std::out_of_range(std::string(__FUNCTION__) + ": index: " + std::to_string(index) +
									" out of range (size: " + std::to_string(size_) + ")");
		}

		size_t internal_index{back_index_ - 1 - index};
		if (internal_index > back_index_)
		{
			// Underflow - this means:
			// 1. Buffer is at capacity
			// 2. Internal index is negative
			// 3. Need to wrap around internal index
			internal_index += capacity_;
		}
		return data_[internal_index];
	}

	T &Back(void)
	{
		// The last inserted element will be at index 0
		return At(0);
	}

	T &Front(void)
	{
		return At(size_ - 1);
	}

	T &operator[](size_t index) const
	{
		return At(index);
	}

	size_t Size(void) const
	{
		return size_;
	}

	size_t Capacity(void) const
	{
		return capacity_;
	}
};