#include "forward_list_impl.h"

#include <utility>

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return begin();
}

ForwardList::ConstIterator ForwardList::cend() const {
    return end();
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

ForwardList::ForwardList() : head_(new Node()), size_(0) {}

ForwardList::ForwardList(const ForwardList& other) : ForwardList() {
    Node* current = head_;

    try {
        for (Node* p = other.head_->next_; p != nullptr; p = p->next_) {
            current->next_ = new Node(p->value_);
            current = current->next_;
            ++size_;
        }
    }
    catch (...) {
        Clear();
        delete head_;
        throw;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) : ForwardList() {
    Node* current = head_;

    for (size_t i = 0; i < count; ++i) {
        current->next_ = new Node(value);
        current = current->next_;
        ++size_;
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> list) : ForwardList() {
    Node* current = head_;

    for (int32_t value : list) {
        current->next_ = new Node(value);
        current = current->next_;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this == &other) {
        return *this;
    }

    ForwardList temp(other);

    std::swap(head_->next_, temp.head_->next_);
    std::swap(size_, temp.size_);

    return *this;
}

ForwardList::~ForwardList() {
    Clear();
    delete head_;
}

void ForwardList::PushFront(int32_t value) {
    head_->next_ = new Node(value, head_->next_);
    ++size_;
}

void ForwardList::PopFront() {
    if (head_->next_ == nullptr) {
        return;
    }

    Node* old = head_->next_;
    head_->next_ = old->next_;

    delete old;
    --size_;
}

void ForwardList::Remove(int32_t value) {
    Node* current = head_;

    while (current->next_ != nullptr) {
        if (current->next_->value_ == value) {
            Node* old = current->next_;
            current->next_ = old->next_;

            delete old;
            --size_;
        }
        else {
            current = current->next_;
        }
    }
}

void ForwardList::Clear() {
    while (head_->next_ != nullptr) {
        PopFront();
    }
}

bool ForwardList::FindByValue(int32_t value) {
    for (auto it = begin(); it != end(); ++it) {
        if (*it == value) {
            return true;
        }
    }

    return false;
}

void ForwardList::Print(std::ostream& out) {
    out << *this;
}

int32_t ForwardList::Front() const {
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}

std::ostream& operator<<(std::ostream& out, const ForwardList& list) {
    bool first = true;

    for (auto it = list.begin(); it != list.end(); ++it) {
        if (!first) {
            out << ' ';
        }

        out << *it;
        first = false;
    }

    return out;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (this == &other || other.size_ == 0) {
        return;
    }

    Node* position = const_cast<Node*>(pos.position_);

    if (position == nullptr) {
        return;
    }

    Node* last = other.head_->next_;

    while (last->next_ != nullptr) {
        last = last->next_;
    }

    last->next_ = position->next_;
    position->next_ = other.head_->next_;

    other.head_->next_ = nullptr;

    size_ += other.size_;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(
    ConstIterator pos,
    ForwardList& other,
    ConstIterator it
) {
    Node* position = const_cast<Node*>(pos.position_);
    Node* before = const_cast<Node*>(it.position_);

    if (position == nullptr || before == nullptr) {
        return;
    }

    Node* element = before->next_;

    if (element == nullptr) {
        return;
    }

    if (this == &other) {
        if (position == before || position == element) {
            return;
        }
    }

    before->next_ = element->next_;

    element->next_ = position->next_;
    position->next_ = element;

    if (this != &other) {
        ++size_;
        --other.size_;
    }
}

void ForwardList::SpliceAfter(
    ConstIterator pos,
    ForwardList& other,
    ConstIterator first,
    ConstIterator last
) {
    Node* position = const_cast<Node*>(pos.position_);
    Node* before = const_cast<Node*>(first.position_);
    Node* after = const_cast<Node*>(last.position_);

    if (position == nullptr || before == nullptr) {
        return;
    }

    Node* range_begin = before->next_;

    if (range_begin == nullptr || range_begin == after) {
        return;
    }

    Node* range_end = range_begin;
    size_t count = 1;

    while (range_end != nullptr && range_end->next_ != after) {
        range_end = range_end->next_;
        ++count;
    }

    if (range_end == nullptr) {
        return;
    }

    if (this == &other) {
        if (position == before) {
            return;
        }

        for (Node* p = range_begin; p != after; p = p->next_) {
            if (p == position) {
                return;
            }
        }
    }

    before->next_ = after;

    range_end->next_ = position->next_;
    position->next_ = range_begin;

    if (this != &other) {
        size_ += count;
        other.size_ -= count;
    }
}
// your code goes here
