namespace core {

    template <class V>
    inline queue_t<V>::queue_t() : obj(new HOLD) {}

    template <class V>
    inline void queue_t<V>::push_front(const V& value) {
        OBJECT* newNode = new OBJECT(value);
        if (obj->size == 0) {
            obj->first = obj->last = newNode;
        } else {
            newNode->next = obj->first;
            obj->first->prev = newNode;
            obj->first = newNode;
        }
        obj->size++;
    }

    template <class V>
    inline void queue_t<V>::push_back(const V& value) {
        OBJECT* newNode = new OBJECT(value);
        if (obj->size == 0) {
            obj->first = obj->last = newNode;
        } else {
            newNode->prev = obj->last;
            obj->last->next = newNode;
            obj->last = newNode;
        }
        obj->size++;
    }

    template <class V>
    inline void queue_t<V>::pop_front() {
        if (obj->size == 0) return;

        OBJECT* temp = obj->first;
        obj->first = obj->first->next;
        if (obj->first) {
            obj->first->prev = nullptr;
        } else {
            obj->last = nullptr;
        }
        delete temp;
        obj->size--;
    }

    template <class V>
    inline void queue_t<V>::pop_back() {
        if (obj->size == 0) return;

        OBJECT* temp = obj->last;
        obj->last = obj->last->prev;
        if (obj->last) {
            obj->last->next = nullptr;
        } else {
            obj->first = nullptr;
        }
        delete temp;
        obj->size--;
    }

    template <class V>
    inline bool queue_t<V>::remove(u64 index) {
        if (index >= obj->size) {
            return false;
        }

        OBJECT* current = obj->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        if (current->prev) {
            current->prev->next = current->next;
        } else {
            obj->first = current->next;
        }

        if (current->next) {
            current->next->prev = current->prev;
        } else {
            obj->last = current->prev;
        }

        delete current;
        obj->size--;
        return true;
    }

    template <class V>
    inline bool queue_t<V>::remove(u64 begin, u64 len) {
        if (begin + len > obj->size) {
            return false;
        }

        for (u64 i = 0; i < len; ++i) {
            OBJECT* current = obj->first;
            for (u64 j = 0; j < begin; ++j) {
                current = current->next;
            }

            if (current->prev) {
                current->prev->next = current->next;
            } else {
                obj->first = current->next;
            }

            if (current->next) {
                current->next->prev = current->prev;
            } else {
                obj->last = current->prev;
            }

            OBJECT* toDelete = current;
            current = current->next;
            delete toDelete;
            obj->size--;
        }
        return true;
    }

    template <class V>
    inline V& queue_t<V>::front(bool& success) {
        if (obj->size == 0) {
            success = false;
            static V defaultValue;
            return defaultValue;
        }
        success = true;
        return obj->first->data;
    }

    template <class V>
    inline V& queue_t<V>::back(bool& success) {
        if (obj->size == 0) {
            success = false;
            static V defaultValue;
            return defaultValue;
        }
        success = true;
        return obj->last->data;
    }

    template <class V>
    inline bool queue_t<V>::insert(u64 index, const V& value) {
        if (index > obj->size) {
            return false;
        }

        if (index == 0) {
            push_front(value);
        } elif (index == obj->size) {
            push_back(value);
        } else {
            OBJECT* current = obj->first;
            for (u64 i = 0; i < index - 1; ++i) {
                current = current->next;
            }
            OBJECT* newNode = new OBJECT(value);
            newNode->next = current->next;
            newNode->prev = current;
            current->next->prev = newNode;
            current->next = newNode;
            obj->size++;
        }
        return true;
    }

    template <class V>
    inline bool queue_t<V>::swap(u64 index1, u64 index2) {
        if (index1 >= obj->size || index2 >= obj->size) {
            return false;
        }

        OBJECT* node1 = obj->first;
        for (u64 i = 0; i < index1; ++i) {
            node1 = node1->next;
        }

        OBJECT* node2 = obj->first;
        for (u64 i = 0; i < index2; ++i) {
            node2 = node2->next;
        }

        V temp = node1->data;
        node1->data = node2->data;
        node2->data = temp;
        return true;
    }

    template <class V>
    inline u64 queue_t<V>::size() const {
        return obj->size;
    }

    template <class V>
    inline bool queue_t<V>::empty() const {
        return obj->size == 0;
    }

    template <class V>
    inline queue_t<V> queue_t<V>::sub(u64 begin, u64 len) {
        if (begin + len > obj->size) {
            return queue_t<V>(); // Return an empty queue
        }

        queue_t<V> subQueue;
        OBJECT* current = obj->first;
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
    inline typename queue_t<V>::OBJECT* queue_t<V>::iter_from_top() {
        obj->active = obj->first;
        return obj->first;
    }

    template <class V>
    inline typename queue_t<V>::OBJECT* queue_t<V>::iter_from_back() {
        obj->active = obj->last;
        return obj->last;
    }

    template <class V>
    inline typename queue_t<V>::OBJECT* queue_t<V>::next() const noexcept {
        if (obj->active == nullptr) {
            obj->active = obj->first;
        } else {
            obj->active = obj->active->next;
            if (obj->active == nullptr) {
                obj->active = obj->first;
            }
        }
        return obj->active;
    }

    template <class V>
    inline typename queue_t<V>::OBJECT* queue_t<V>::prev() const noexcept {
        if (obj->active == nullptr) {
            obj->active = obj->last;
        } else {
            obj->active = obj->active->prev;
            if (obj->active == nullptr) {
                obj->active = obj->last;
            }
        }
        return obj->active;
    }

    template <class V>
    inline optional_t<V> queue_t<V>::at(u64 index) {
        if (index >= obj->size) {
            return optional_t<V>();
        }

        OBJECT* current = obj->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        return optional_t<V>(current->data);
    }

    template <class V>
    inline optional_t<V> queue_t<V>::operator[](u64 index) {
        return at(index);
    }

    template <class V>
    inline typename queue_t<V>::OBJECT* queue_t<V>::get(u64 index) {
        if (index >= obj->size) {
            return nullptr;
        }

        OBJECT* current = obj->first;
        for (u64 i = 0; i < index; ++i) {
            current = current->next;
        }

        return current;
    }

    template <class V>
    inline typename queue_t<V>::OBJECT* queue_t<V>::get() {
        return obj->active;
    }

}