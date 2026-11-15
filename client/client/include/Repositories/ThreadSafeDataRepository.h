#pragma once

#include <boost/unordered/concurrent_flat_map.hpp>
#include <boost/container_hash/hash.hpp>
#include <functional>
#include <utility>
#include <cstddef>

namespace client::core {

    template<typename Key, typename Value, typename Hash = boost::hash<Key>,typename KeyEqual = std::equal_to<Key>>
    class ThreadSafeRepository {
    public:
        using Map = boost::concurrent_flat_map<Key, Value, Hash, KeyEqual>;

        static ThreadSafeRepository& instance() {
            static ThreadSafeRepository repository;
            return repository;
        }

        ThreadSafeRepository(const ThreadSafeRepository&) = delete;
        ThreadSafeRepository& operator=(const ThreadSafeRepository&) = delete;
        ThreadSafeRepository(ThreadSafeRepository&&) = delete;
        ThreadSafeRepository& operator=(ThreadSafeRepository&&) = delete;

        template<typename K, typename V>
        bool insert(K&& key, V&& value) {
            return _items.emplace(
                std::forward<K>(key),
                std::forward<V>(value)
            );
        }

        template<typename Func>
        bool withRead(
            const Key& key,
            Func&& func
        ) const {
            return _items.cvisit(
                key,
                [&](const auto& entry) {
                    std::invoke(func, entry.second);
                }
            ) != 0;
        }

        template<typename Func>
        bool withWrite(
            const Key& key,
            Func&& func
        ) {
            return _items.visit(
                key,
                [&](auto& entry) {
                    std::invoke(func, entry.second);
                }
            ) != 0;
        }

        template<typename Func>
        std::size_t forEach(Func&& func) const {
            return _items.cvisit_all(
                [&](const auto& entry) {
                    std::invoke(
                        func,
                        entry.first,
                        entry.second
                    );
                }
            );
        }

        std::optional<Value> get(const Key& key) const {
            std::optional<Value> result;

            _items.cvisit(key, [&](const auto& entry) {
                result.emplace(entry.second);
            });

            return result;
        }

        bool contains(const Key& key) const {
            return _items.contains(key);
        }

        bool remove(const Key& key) {
            return _items.erase(key) != 0;
        }

        std::size_t size() const {
            return _items.size();
        }

        void clear() {
            _items.clear();
        }

    private:
        ThreadSafeRepository() = default;
        ~ThreadSafeRepository() = default;

        Map _items;
    };

}
