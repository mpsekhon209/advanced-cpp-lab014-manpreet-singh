#include "project/set.h"

#include <algorithm>
#include <iterator>

Set::Set() = default;

bool Set::empty() const noexcept {
    return elements_.empty();
}

std::size_t Set::size() const noexcept {
    return elements_.size();
}

bool Set::contains(int value) const {
    return containsInternal(value);
}

bool Set::insert(int value) {
    if (containsInternal(value)) {
        return false;
    }

    elements_.push_back(value);
    return true;
}

bool Set::erase(int value) {
    const auto position = std::find(elements_.begin(), elements_.end(), value);
    if (position == elements_.end()) {
        return false;
    }

    elements_.erase(position);
    return true;
}

void Set::clear() {
    elements_.clear();
}

std::vector<int> Set::toVector() const {
    std::vector<int> sorted = elements_;
    std::sort(sorted.begin(), sorted.end());
    return sorted;
}

bool Set::isSubsetOf(const Set& other) const {
    if (size() > other.size()) {
        return false;
    }

    const std::vector<int> sorted = toVector();
    const std::vector<int> otherSorted = other.toVector();
    return std::includes(otherSorted.begin(), otherSorted.end(), sorted.begin(), sorted.end());
}

bool Set::equals(const Set& other) const {
    return size() == other.size() && toVector() == other.toVector();
}

Set Set::unionWith(const Set& other) const {
    const std::vector<int> sorted = toVector();
    const std::vector<int> otherSorted = other.toVector();
    Set result;
    std::set_union(sorted.begin(), sorted.end(), otherSorted.begin(), otherSorted.end(),
                   std::back_inserter(result.elements_));
    return result;
}

Set Set::intersectionWith(const Set& other) const {
    const std::vector<int> sorted = toVector();
    const std::vector<int> otherSorted = other.toVector();
    Set result;
    std::set_intersection(sorted.begin(), sorted.end(), otherSorted.begin(), otherSorted.end(),
                          std::back_inserter(result.elements_));
    return result;
}

Set Set::difference(const Set& other) const {
    const std::vector<int> sorted = toVector();
    const std::vector<int> otherSorted = other.toVector();
    Set result;
    std::set_difference(sorted.begin(), sorted.end(), otherSorted.begin(), otherSorted.end(),
                        std::back_inserter(result.elements_));
    return result;
}

bool Set::containsInternal(int value) const {
    return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
}
