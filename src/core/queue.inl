namespace core {

    template <class V>
    inline Queue<V>::Queue() : hold_(new HOLD) {}

    template <class V>
    inline void Queue<V>::push_front(const V& value) {
        NODE* newNode = new NODE(value);
        if (hold_->size == 0) {
            hold_->first = hold_->last = newNode;
        } else {
            newNode->next = hold_->first;
            hold_->first->prev = newNode;
            hold_->first = newNode;
        }
        hold_->size++;
    }

    template <class V>
    inline void Queue<V>::push_back(const V& value) {
        NODE* newNode = new NODE(value);
        if (hold_->size == 0) {
            hold_->first = hold_->last = newNode;
        } else {
            newNode->prev = hold_->last;
            hold_->last->next = newNode;
            hold_->last = newNode;
        }
        hold_->size++;
    }

    template <class V>
    inline void Queue<V>::pop_front() {
        if (hold_->size == 0) return;

        NODE* temp = hold_->first;
        hold_->first = hold_->first->next;
        if (hold_->first) {
            hold_->first->prev = nullptr;
        } else {
            hold_->last = nullptr;
        }
        delete temp;
        hold_->size--;
    }

    template <class V>
    inline void Queue<V>::pop_back() {
        if (hold_->size == 0) return;

        NODE* temp = hold_->last;
        hold_->last = hold_->last->prev;
        if (hold_->last) {
            hold_->last->next = nullptr;
        } else {
            hold_->first = nullptr;
        }
        delete temp;
        hold_->size--;
    }

    template <class V>
    inline bool Queue<V>::remove(u64 index) {
        if (index >= hold_->size) {
            return false;
        }

        NODE* current = hold_->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        if (current->prev) {
            current->prev->next = current->next;
        } else {
            hold_->first = current->next;
        }

        if (current->next) {
            current->next->prev = current->prev;
        } else {
            hold_->last = current->prev;
        }

        delete current;
        hold_->size--;
        return true;
    }

    template <class V>
    inline bool Queue<V>::remove(u64 begin, u64 len) {
        if (begin + len > hold_->size) {
            return false;
        }

        for (u64 i = 0; i < len; ++i) {
            NODE* current = hold_->first;
            for (u64 j = 0; j < begin; ++j) {
                current = current->next;
            }

            if (current->prev) {
                current->prev->next = current->next;
            } else {
                hold_->first = current->next;
            }

            if (current->next) {
                current->next->prev = current->prev;
            } else {
                hold_->last = current->prev;
            }

            NODE* toDelete = current;
            current = current->next;
            delete toDelete;
            hold_->size--;
        }
        return true;
    }

    template <class V>
    inline V& Queue<V>::front(bool& success) {
        if (hold_->size == 0) {
            success = false;
            static V defaultValue;
            return defaultValue;
        }
        success = true;
        return hold_->first->data;
    }

    template <class V>
    inline V& Queue<V>::back(bool& success) {
        if (hold_->size == 0) {
            success = false;
            static V defaultValue;
            return defaultValue;
        }
        success = true;
        return hold_->last->data;
    }

    template <class V>
    inline bool Queue<V>::insert(u64 index, const V& value) {
        if (index > hold_->size) {
            return false;
        }

        if (index == 0) {
            push_front(value);
        } elif (index == hold_->size) {
            push_back(value);
        } else {
            NODE* current = hold_->first;
            for (u64 i = 0; i < index - 1; ++i) {
                current = current->next;
            }
            NODE* newNode = new NODE(value);
            newNode->next = current->next;
            newNode->prev = current;
            current->next->prev = newNode;
            current->next = newNode;
            hold_->size++;
        }
        return true;
    }

    template <class V>
    inline bool Queue<V>::swap(u64 index1, u64 index2) {
        if (index1 >= hold_->size || index2 >= hold_->size) {
            return false;
        }

        NODE* node1 = hold_->first;
        for (u64 i = 0; i < index1; ++i) {
            node1 = node1->next;
        }

        NODE* node2 = hold_->first;
        for (u64 i = 0; i < index2; ++i) {
            node2 = node2->next;
        }

        V temp = node1->data;
        node1->data = node2->data;
        node2->data = temp;
        return true;
    }

    template <class V>
    inline u64 Queue<V>::size() const {
        return hold_->size;
    }

    template <class V>
    inline bool Queue<V>::empty() const {
        return hold_->size == 0;
    }

    template <class V>
    inline Queue<V> Queue<V>::sub(u64 begin, u64 len) {
        if (begin + len > hold_->size) {
            return Queue<V>(); // Return an empty queue
        }

        Queue<V> subQueue;
        NODE* current = hold_->first;
        for (u64 i = 0; i < begin; ++i) {
            current = current->next;
        }

        for (u64 i = 0; i < len; ++i) {
            subQueue.push_back(current->data);
            current = current->next;
        }

        return subQueue;
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::iter_from_top() {
        hold_->active = hold_->first;
        return hold_->first;
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::iter_from_back() {
        hold_->active = hold_->last;
        return hold_->last;
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::next() const noexcept {
        if (hold_->active == nullptr) {
            hold_->active = hold_->first;
        } else {
            hold_->active = hold_->active->next;
            if (hold_->active == nullptr) {
                hold_->active = hold_->first;
            }
        }
        return hold_->active;
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::prev() const noexcept {
        if (hold_->active == nullptr) {
            hold_->active = hold_->last;
        } else {
            hold_->active = hold_->active->prev;
            if (hold_->active == nullptr) {
                hold_->active = hold_->last;
            }
        }
        return hold_->active;
    }

    template <class V>
    inline Optional<V> Queue<V>::at(u64 index) {
        if (index >= hold_->size) {
            return Optional<V>();
        }

        NODE* current = hold_->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        return Optional<V>(current->data);
    }

    template <class V>
    inline Optional<V> Queue<V>::operator[](u64 index) {
        return at(index);
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::get(u64 index) {
        if (index >= hold_->size) {
            return nullptr;
        }

        NODE* current = hold_->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        return current;
    }

    template <class V>
    inline typename Queue<V>::NODE* Queue<V>::get() {
        return hold_->active;
    }

}