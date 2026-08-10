#pragma once

#include <array>

template <typename Element, size_t Capacity, bool PerformErrorChecks = false>
class CircularBuffer
{
	private:
	std::array<Element, Capacity> data_{};

	protected:
	size_t size_{};
	size_t write_index_{};

	public:
	template <typename U>
	void PushBack(U &&t)
	{
		data_[write_index_] = std::forward<U>(t);
		write_index_ = write_index_ < Capacity - 1 ? (write_index_ + 1) : 0;
		if (size_ < Capacity)
		{
			size_++;
		}
	}

	Element* At(const size_t &index)
	{
		if constexpr (PerformErrorChecks)
		{
			assert(index < size_);
		}

		if (index >= size_)
		{
			return nullptr;
		}

		return &operator[](index);
	}

	Element &operator[](const size_t &index)
	{
		if constexpr (PerformErrorChecks)
		{
			assert(index < size_);
		}

		auto last_write_index{write_index_ > 0 ? (write_index_ - 1) : (Capacity - 1)};
		auto internal_index{last_write_index - index};
		if (index > last_write_index)
		{
			// Underflow
			internal_index += Capacity;
		}
		return data_[internal_index];
	}

	size_t Size(void) const
	{
		return size_;
	}
};