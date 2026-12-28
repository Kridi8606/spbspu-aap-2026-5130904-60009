#include "composite-shape.hpp"
#include <cstddef>
#include <stdexcept>

namespace safarbekov
{
  static void destroyShapes(Shape** shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    delete[] shapes;
  }
}

safarbekov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

safarbekov::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  Shape** const copies = new Shape*[other.size_];
  std::size_t copied = 0;
  try
  {
    while (copied < other.size_)
    {
      copies[copied] = other.shapes_[copied]->clone();
      ++copied;
    }
  }
  catch (...)
  {
    destroyShapes(copies, copied);
    throw;
  }
  shapes_ = copies;
  size_ = other.size_;
}

safarbekov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

safarbekov::CompositeShape& safarbekov::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

safarbekov::CompositeShape& safarbekov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

safarbekov::CompositeShape::~CompositeShape()
{
  destroyShapes(shapes_, size_);
}

void safarbekov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void safarbekov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void safarbekov::CompositeShape::add(std::size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("index is out of range");
  }
  Shape** const next = new Shape*[size_ + 1];
  Shape* copy = nullptr;
  try
  {
    copy = shape.clone();
  }
  catch (...)
  {
    delete[] next;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  next[index] = copy;
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = next;
  ++size_;
}

safarbekov::Shape& safarbekov::CompositeShape::first()
{
  checkNotEmpty();
  return *shapes_[0];
}

const safarbekov::Shape& safarbekov::CompositeShape::first() const
{
  checkNotEmpty();
  return *shapes_[0];
}

safarbekov::Shape& safarbekov::CompositeShape::last()
{
  checkNotEmpty();
  return *shapes_[size_ - 1];
}

const safarbekov::Shape& safarbekov::CompositeShape::last() const
{
  checkNotEmpty();
  return *shapes_[size_ - 1];
}

safarbekov::Shape& safarbekov::CompositeShape::at(std::size_t index)
{
  checkIndex(index);
  return *shapes_[index];
}

const safarbekov::Shape& safarbekov::CompositeShape::at(std::size_t index) const
{
  checkIndex(index);
  return *shapes_[index];
}

safarbekov::Shape& safarbekov::CompositeShape::get(std::size_t index)
{
  return *shapes_[index];
}

const safarbekov::Shape& safarbekov::CompositeShape::get(std::size_t index) const
{
  return *shapes_[index];
}

void safarbekov::CompositeShape::remove(std::size_t index)
{
  checkIndex(index);
  Shape** const next = new Shape*[size_ - 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    next[i - 1] = shapes_[i];
  }
  delete shapes_[index];
  delete[] shapes_;
  shapes_ = next;
  --size_;
}

void safarbekov::CompositeShape::dropFirst()
{
  checkNotEmpty();
  remove(0);
}

void safarbekov::CompositeShape::dropLast()
{
  checkNotEmpty();
  remove(size_ - 1);
}

void safarbekov::CompositeShape::clear()
{
  destroyShapes(shapes_, size_);
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t safarbekov::CompositeShape::size() const
{
  return size_;
}

bool safarbekov::CompositeShape::empty() const
{
  return size_ == 0;
}

void safarbekov::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const shapes = shapes_;
  const std::size_t size = size_;
  shapes_ = other.shapes_;
  size_ = other.size_;
  other.shapes_ = shapes;
  other.size_ = size;
}

void safarbekov::CompositeShape::checkNotEmpty() const
{
  if (size_ == 0)
  {
    throw std::out_of_range("composite shape is empty");
  }
}

void safarbekov::CompositeShape::checkIndex(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("index is out of range");
  }
}
