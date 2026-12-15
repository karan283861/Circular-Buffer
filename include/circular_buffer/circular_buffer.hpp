#pragma once

#include <array>
#include <cassert>

template <typename Element, std::size_t Capacity, bool PerformErrorChecks = false> class CircularBuffer
{
	private:
	std::array<Element, Capacity> data_{};

	protected:
	std::size_t size_{};
	std::size_t write_index_{};

	public:
	CircularBuffer() = default;
	CircularBuffer(const CircularBuffer&) = default;
	CircularBuffer& operator=(const CircularBuffer&) = default;
	~CircularBuffer() = default;

	CircularBuffer& operator=(CircularBuffer&& other)
	{
		// Custom move operator - if the source and destination buffers are both empty (size_ == 0), we should prevent
		// unnecessary moves for unused items in the data_ array.
		if (!(size_ == 0 && other.size_ == 0))
		{
			size_ = other.size_;
			write_index_ = other.write_index_;
			for (auto i{std::size_t{0}}; i < other.size_; i++)
			{
				data_[i] = std::move(other.data_[i]);
			}
		}

		return *this;
	}

	CircularBuffer(CircularBuffer&& other)
	{
		*this = std::move(other);
	}

	template <typename U> void PushBack(U&& element)
	{
		data_[write_index_] = std::forward<U>(element);
		write_index_ = write_index_ < Capacity - 1 ? (write_index_ + 1) : 0;
		if (size_ < Capacity)
		{
			size_++;
		}
	}

	Element* At(const std::size_t index)
	{
		if constexpr (PerformErrorChecks)
		{
			assert(index >= 0 && index < size_);
		}

		if (index >= size_)
		{
			return nullptr;
		}

		return &operator[](index);
	}

	Element& operator[](const std::size_t index)
	{
		if constexpr (PerformErrorChecks)
		{
			assert(index >= 0 && index < size_);
		}

		auto last_write_index{write_index_ > 0 ? (write_index_ - 1) : (Capacity - 1)};
		auto internal_index{last_write_index - index};
		if (index > last_write_index)
		{
			// Underflow.
			internal_index += Capacity;
		}

		if constexpr (PerformErrorChecks)
		{
			assert(internal_index >= 0 && internal_index < size_);
		}

		return data_[internal_index];
	}

	std::size_t Size() const
	{
		return size_;
	}
};