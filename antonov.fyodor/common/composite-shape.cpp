#include "composite-shape.hpp"

#include <stdexcept>

namespace
{

  void checkIndex(const std::size_t index, const std::size_t size)
  {
    if (index >= size)
    {
      throw std::out_of_range("Composite shape index is out of range");
    }
  }

}

antonov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

antonov::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  shapes_ = new Shape *[other.size_];
  capacity_ = other.size_;
  try
  {
    for (std::size_t index = 0; index < other.size_; ++index)
    {
      shapes_[index] = other.shapes_[index]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
    throw;
  }
}

antonov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

antonov::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

antonov::CompositeShape &antonov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this == &other)
  {
    return *this;
  }

  CompositeShape copy(other);

  clear();
  delete[] shapes_;

  shapes_ = copy.shapes_;
  size_ = copy.size_;
  capacity_ = copy.capacity_;

  copy.shapes_ = nullptr;
  copy.size_ = 0;
  copy.capacity_ = 0;

  return *this;
}

antonov::CompositeShape &antonov::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this == &other)
  {
    return *this;
  }
  clear();
  delete[] shapes_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  capacity_ = other.capacity_;
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
  return *this;
}

void antonov::CompositeShape::append(const Shape &shape)
{
  insert(shape, size_);
}

void antonov::CompositeShape::preappend(const Shape &shape)
{
  insert(shape, 0);
}

void antonov::CompositeShape::add(const Shape &shape, const std::size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("Composite shape index is out of range");
  }
  insert(shape, index);
}

antonov::Shape &antonov::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

const antonov::Shape &antonov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

antonov::Shape &antonov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

const antonov::Shape &antonov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

antonov::Shape &antonov::CompositeShape::at(const std::size_t index)
{
  checkIndex(index, size_);
  return *shapes_[index];
}

const antonov::Shape &antonov::CompositeShape::at(const std::size_t index) const
{
  checkIndex(index, size_);
  return *shapes_[index];
}

antonov::Shape &antonov::CompositeShape::get(const std::size_t index)
{
  return *shapes_[index];
}

const antonov::Shape &antonov::CompositeShape::get(const std::size_t index) const
{
  return *shapes_[index];
}

void antonov::CompositeShape::remove(const std::size_t index)
{
  checkIndex(index, size_);
  delete shapes_[index];
  for (std::size_t next = index; next + 1 < size_; ++next)
  {
    shapes_[next] = shapes_[next + 1];
  }
  --size_;
}

void antonov::CompositeShape::dropFirst()
{
  remove(0);
}

void antonov::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void antonov::CompositeShape::clear() noexcept
{
  for (std::size_t index = 0; index < size_; ++index)
  {
    delete shapes_[index];
  }
  size_ = 0;
}

std::size_t antonov::CompositeShape::size() const noexcept
{
  return size_;
}

bool antonov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void antonov::CompositeShape::insert(const Shape &shape, const std::size_t index)
{
  Shape *const clone = shape.clone();
  if (size_ == capacity_)
  {
    const std::size_t next_capacity = capacity_ + 1;
    Shape **next = nullptr;
    try
    {
      next = new Shape *[next_capacity];
    }
    catch (...)
    {
      delete clone;
      throw;
    }
    for (std::size_t current = 0; current < index; ++current)
    {
      next[current] = shapes_[current];
    }
    next[index] = clone;
    for (std::size_t current = index; current < size_; ++current)
    {
      next[current + 1] = shapes_[current];
    }
    delete[] shapes_;
    shapes_ = next;
    capacity_ = next_capacity;
  }
  else
  {
    for (std::size_t current = size_; current > index; --current)
    {
      shapes_[current] = shapes_[current - 1];
    }
    shapes_[index] = clone;
  }
  ++size_;
}
