#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "EventTypes.h"

namespace client::model::event {
    class EventReactor {
        struct Envelope {
            std::type_index type;
            std::shared_ptr<const void> data;
            events::EventOrigin origin;
        };

        struct QueueState {
            std::mutex mutex;
            std::deque<Envelope> pending;
            bool closed = false;
        };

        struct Slot {
            std::function<void(const void*, events::EventOrigin)> callback;
            bool active = true;
        };

    public:
        class Sender {
        public:
            template<class Event>
            bool post(Event&& event, events::EventOrigin origin = events::EventOrigin::INTERNAL) const {
                using T = std::decay_t<Event>;
                auto queue = queue_.lock();
                if (!queue) return false;

                auto data = std::make_shared<const T>(std::forward<Event>(event));
                std::lock_guard lock(queue->mutex);
                if (queue->closed) return false;
                queue->pending.push_back({std::type_index(typeid(T)), std::move(data), origin});
                return true;
            }

        private:
            friend class EventReactor;
            explicit Sender(std::weak_ptr<QueueState> queue) : queue_(std::move(queue)) {}
            std::weak_ptr<QueueState> queue_;
        };

        class Subscription {
        public:
            Subscription() = default;
            Subscription(const Subscription&) = delete;
            Subscription& operator=(const Subscription&) = delete;
            Subscription(Subscription&&) noexcept = default;

            Subscription& operator=(Subscription&& other) noexcept {
                if (this != &other) {
                    reset();
                    slot_ = std::move(other.slot_);
                    owner_ = other.owner_;
                }
                return *this;
            }

            ~Subscription() { reset(); }

            void reset() {
                if (auto slot = slot_.lock()) {
                    assert(std::this_thread::get_id() == owner_);
                    slot->active = false;
                }
                slot_.reset();
            }

        private:
            friend class EventReactor;
            Subscription(std::weak_ptr<Slot> slot, std::thread::id owner)
                : slot_(std::move(slot)), owner_(owner) {}
            std::weak_ptr<Slot> slot_;
            std::thread::id owner_{};
        };

        EventReactor() : owner_(std::this_thread::get_id()) {}
        EventReactor(const EventReactor&) = delete;
        EventReactor& operator=(const EventReactor&) = delete;
        EventReactor(EventReactor&&) = delete;
        EventReactor& operator=(EventReactor&&) = delete;

        ~EventReactor() {
            std::lock_guard lock(queue_->mutex);
            queue_->closed = true;
            queue_->pending.clear();
        }


        void bindToCurrentThread() {
            assert(handlers_.empty() && !handling_);
            owner_ = std::this_thread::get_id();
        }

        Sender sender() const { return Sender{queue_}; }

        // template<class Event, class Callback>
        // Subscription subscribe(Callback&& callback) {
        //     assert(std::this_thread::get_id() == owner_);
        //     std::function<void(const Event&)> fn(std::forward<Callback>(callback));
        //     auto slot = std::make_shared<Slot>();
        //     slot->callback = [fn = std::move(fn)](const void* raw) {
        //         fn(*static_cast<const Event*>(raw));
        //     };
        //     handlers_[std::type_index(typeid(Event))].push_back(slot);
        //     return Subscription{slot, owner_};
        // }
        template<class Event, class Callback>
        Subscription subscribe(Callback&& callback) {
            assert(std::this_thread::get_id() == owner_);

            using Fn = std::decay_t<Callback>;

            auto slot = std::make_shared<Slot>();

            slot->callback = [
                fn = Fn(std::forward<Callback>(callback))
            ](
                const void* raw,
                events::EventOrigin origin
            ) mutable {
                const auto& event =
                    *static_cast<const Event*>(raw);

                if constexpr (
                    std::is_invocable_v<
                        Fn&, const Event&, events::EventOrigin
                    >
                ) {
                    std::invoke(fn, event, origin);
                }
                else if constexpr (
                    std::is_invocable_v<Fn&, const Event&>
                ) {
                    std::invoke(fn, event);
                }
                else {
                    static_assert(
                        std::is_invocable_v<Fn&, const Event&>,
                        "Invalid EventReactor callback signature"
                    );
                }
            };

            handlers_[std::type_index(typeid(Event))]
                .push_back(slot);

            return Subscription{slot, owner_};
        }

        std::size_t handleEvents() {
            assert(std::this_thread::get_id() == owner_);
            assert(!handling_);
            handling_ = true;
            struct ResetFlag { bool& flag; ~ResetFlag() { flag = false; } } reset{handling_};

            std::deque<Envelope> batch;
            {
                std::lock_guard lock(queue_->mutex);
                batch.swap(queue_->pending);
            }

            for (const auto& event : batch) {
                auto it = handlers_.find(event.type);
                if (it == handlers_.end()) continue;
                auto subscribers = it->second;
                for (const auto& subscriber : subscribers) {
                    if (subscriber->active) subscriber->callback(event.data.get(), event.origin);
                }
            }

            for (auto it = handlers_.begin(); it != handlers_.end();) {
                std::erase_if(it->second, [](const auto& slot) { return !slot->active; });
                if (it->second.empty()) it = handlers_.erase(it);
                else ++it;
            }
            return batch.size();
        }

    private:
        std::shared_ptr<QueueState> queue_ = std::make_shared<QueueState>();
        std::unordered_map<std::type_index, std::vector<std::shared_ptr<Slot>>> handlers_;
        std::thread::id owner_;
        bool handling_ = false;
    };
}

