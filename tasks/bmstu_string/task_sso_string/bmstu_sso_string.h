#pragma once

#include <exception>
#include <iostream>
#include <cstring>

namespace bmstu
{
template <typename T>
class basic_string;

using string = basic_string<char>;
using wstring = basic_string<wchar_t>;
using u16string = basic_string<char16_t>;
using u32string = basic_string<char32_t>;

template <typename T>
class basic_string
{
   private:
	static constexpr size_t SSO_CAPACITY = (sizeof(T*) + sizeof(size_t) + sizeof(size_t)) / sizeof(T) - 1;

	struct LongString
	{
		T* ptr;
		size_t size;
		size_t capacity;
	};

	struct ShortString
	{
		T buffer[SSO_CAPACITY + 1];
		unsigned char size;
	};

	union Data
	{
		LongString long_str;
		ShortString short_str;
	};

	Data data_;
	bool is_long_;

	bool is_long() const { return is_long_; }

	T* get_ptr()
	{
		if (is_long_) { return data_.long_str.ptr; }
		else { return data_.short_str.buffer; }
	}

	const T* get_ptr() const
	{
		if (is_long_) { return data_.long_str.ptr; }
		else { return data_.short_str.buffer; }
	}

	size_t get_size() const
	{
		if (is_long_) { return data_.long_str.size; }
		else { return data_.short_str.size; }
	}

	size_t get_capacity() const
	{
		if (is_long_) { return data_.long_str.capacity; }
		else { return SSO_CAPACITY; }
	}

   public:
	// Конструктор по умолчанию
	basic_string() : is_long_(false)
	{
		// Инициализируем короткую строку
		data_.short_str.buffer[0] = static_cast<T>('\0');
		data_.short_str.size = 0;
	}

	basic_string(size_t size) {}

	basic_string(std::initializer_list<T> il) {}

	basic_string(const T* c_str) {}

	basic_string(const basic_string& other) {}

	basic_string(basic_string&& dying) noexcept {}

	~basic_string() {}

	const T* c_str() const { return get_ptr(); }

	size_t size() const { return get_size(); }

	bool is_using_sso() const
	{ return !is_long_; }

	size_t capacity() const { return get_capacity(); }

	basic_string& operator=(basic_string&& other) noexcept { return *this; }

	basic_string& operator=(const T* c_str) { return *this; }

	basic_string& operator=(const basic_string& other) { return *this; }

	friend basic_string<T> operator+(const basic_string<T>& left, const basic_string<T>& right) { return {}; }

	template <typename S>
	friend S& operator<<(S& os, const basic_string& obj) { os << obj.get_ptr(); return os; }

	template <typename S>
	friend S& operator>>(S& is, basic_string& obj) { return is; }

	basic_string& operator+=(const basic_string& other) { return *this; }

	basic_string& operator+=(T symbol) { return *this; }

	T& operator[](size_t index) noexcept { static T dummy; return dummy; }

	T& at(size_t index) { throw std::out_of_range("Wrong index"); }

	T* data()
	{
		return get_ptr();
	}

   private:
	static size_t strlen_(const T* str)
	{
		if (!str) return 0;
		
		size_t len = 0;
		while (str[len] != static_cast<T>('\0'))
		{
			++len;
		}
		return len;
	}

	void clean_()
	{
		if (is_long_ && data_.long_str.ptr)
		{
			delete[] data_.long_str.ptr;
		}
	}
};
}  // namespace bmstu