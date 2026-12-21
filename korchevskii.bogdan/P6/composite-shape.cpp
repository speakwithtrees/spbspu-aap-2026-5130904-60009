#include "composite-shape.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

korchevskii::CompositeShape::CompositeShape(const CompositeShape& other)
{
  CompositeShape copy;
  copy.reserve(other.size());
  for (std::size_t i = 0; i < other.size(); ++i)
  {
    copy.append(other.get(i));
  }
  swap(copy);
}

korchevskii::CompositeShape::CompositeShape(CompositeShape&& other) noexcept
{
  swap(other);
}

korchevskii::CompositeShape::~CompositeShape() noexcept
{
  clear();
  delete[] shapes_;
}

korchevskii::CompositeShape& korchevskii::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

korchevskii::CompositeShape& korchevskii::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape moved(std::move(other));
    swap(moved);
  }
  return *this;
}

void korchevskii::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void korchevskii::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void korchevskii::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid shape insertion index");
  }
  if ((size_ == capacity_) && (capacity_ > std::numeric_limits< std::size_t >::max() / 2))
  {
    throw std::length_error("Too many shapes");
  }
  Shape* const copy = shape.clone();
  if (!copy)
  {
    throw std::logic_error("Shape clone cannot be null");
  }
  if (size_ == capacity_)
  {
    try
    {
      reserve(empty() ? 1 : capacity_ * 2);
    }
    catch (...)
    {
      delete copy;
      throw;
    }
  }
  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = copy;
  ++size_;
}

korchevskii::Shape& korchevskii::CompositeShape::first()
{
  return at(0);
}

const korchevskii::Shape& korchevskii::CompositeShape::first() const
{
  return at(0);
}

korchevskii::Shape& korchevskii::CompositeShape::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const korchevskii::Shape& korchevskii::CompositeShape::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

korchevskii::Shape& korchevskii::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return get(index);
}

const korchevskii::Shape& korchevskii::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return get(index);
}

korchevskii::Shape& korchevskii::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const korchevskii::Shape& korchevskii::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

bool korchevskii::CompositeShape::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  shapes_[size_] = nullptr;
  return true;
}

bool korchevskii::CompositeShape::dropFirst() noexcept
{
  return remove(0);
}

bool korchevskii::CompositeShape::dropLast() noexcept
{
  return !empty() && remove(size_ - 1);
}

void korchevskii::CompositeShape::clear() noexcept
{
  while (!empty())
  {
    dropLast();
  }
}

std::size_t korchevskii::CompositeShape::size() const noexcept
{
  return size_;
}

bool korchevskii::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void korchevskii::CompositeShape::reserve(std::size_t capacity)
{
  if (capacity > capacity_)
  {
    reallocate(capacity);
  }
}

void korchevskii::CompositeShape::shrink()
{
  if (size_ < capacity_)
  {
    reallocate(size_);
  }
}

std::size_t korchevskii::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void korchevskii::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void korchevskii::CompositeShape::reallocate(std::size_t capacity)
{
  Shape** const storage = (capacity == 0) ? nullptr : new Shape*[capacity];
  for (std::size_t i = 0; i < size_; ++i)
  {
    storage[i] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = storage;
  capacity_ = capacity;
}

void korchevskii::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
}
