#ifndef PROJECTSKYLAKE_EVENT_BUS_H
#define PROJECTSKYLAKE_EVENT_BUS_H

#include <atomic>
#include <concepts>
#include <cstddef>
#include <deque>
#include <exception>
#include <functional>
#include <limits>
#include <list>
#include <memory>
#include <mutex>
#include <thread>
#include <type_traits>
#include <utility>

using EventTypeID = const void*;

template <typename Event>
inline constexpr std::byte g_event_type_token{};

// A process-local type key, not a persistent game/save identity.
template <typename Event>
[[nodiscard]] constexpr EventTypeID event_type_id() noexcept {
    return std::addressof(g_event_type_token<std::remove_cvref_t<Event>>);
}

// Configures the event bus queue.
struct Options {
    std::size_t max_pending_events = 4096;
};

enum class Post_result {
    posted,
    queue_full,
    shutting_down
};

// Reports dispatch counts and conditions that prevented or limited processing.
struct DispatchStats {
    std::size_t m_events_dispatched = 0;
    std::size_t m_callbacks_invoked = 0;
    std::size_t m_callback_failures = 0;
    std::size_t m_remaining_events = 0;
    bool        m_wrong_thread = false;
    bool        m_reentrant_dispatch_attempt = false;
};

using ErrorHandler = std::function<void(EventTypeID, std::exception_ptr)>;

// Stores the connection state and type-erased callback interface for a listener.
struct Connection {
    // Allows destruction through the base interface.
    virtual ~Connection() = default;
    // Invokes the listener with a payload of its registered event type.
    virtual void invoke(const void* event) = 0;

    std::atomic_bool m_connected{true};
};

// Owns a concrete callback behind the type-erased listener interface.
template <typename Event, typename Callback>
struct CallbackModel final : Connection {
    // Stores the forwarded listener callback.
    template <typename T>
    explicit CallbackModel(T&& callback)
        : m_callback{std::forward<T>(callback)} {}

    // Casts the payload back to its event type and invokes the stored callback.
    void invoke(const void* event) override {
        std::invoke(m_callback, *static_cast<const Event*>(event));
    }

    Callback m_callback;
};

// Defines type and payload access for an event stored in the queue.
struct QueuedEvent {
    // Allows destruction through the base interface.
    virtual ~QueuedEvent() = default;
    // Returns the event's process-local type key.
    [[nodiscard]] virtual EventTypeID type_id() const noexcept = 0;
    // Borrows the stored event payload for dispatch.
    [[nodiscard]] virtual const void* data() const noexcept = 0;
};

// Owns a concrete event payload behind the queue's type-erased interface.
template <typename Event>
struct EventModel final : QueuedEvent {
    // Constructs the concrete event payload in place.
    template <typename... Args>
    explicit EventModel(std::in_place_t, Args&&... args) : m_event{std::forward<Args>(args)...} {}

    // Returns the event's process-local type key.
    [[nodiscard]] EventTypeID type_id() const noexcept override {
        return event_type_id<Event>();
    }

    // Borrows the stored event payload for dispatch.
    [[nodiscard]] const void* data() const noexcept override {
        return std::addressof(m_event);
    }

    Event m_event;
};

// Owns a move-only listener handle that disconnects on destruction.
class Subscription {
    friend class EventBus;
    // Tracks an existing listener connection without owning it.
    explicit Subscription(const std::shared_ptr<Connection>& connection) noexcept;

public:
    // Creates a disconnected subscription handle.
    Subscription() noexcept = default;
    // Disconnects the listener when the handle is destroyed.
    ~Subscription();

    // Transfers the listener handle from another subscription.
    Subscription(Subscription&&) noexcept = default;
    // Disables copy assignment.
    Subscription& operator=(const Subscription&) = delete;

    // Disables copy construction.
    Subscription(const Subscription&) = delete;
    // Disconnects the current listener and takes ownership of the incoming handle.
    Subscription& operator=(Subscription&& other) noexcept;

    // Tests whether the subscription is connected.
    explicit operator bool() const noexcept;

    // Marks the listener disconnected while retaining the weak handle for concurrent queries.
    void               disconnect() noexcept;
    // Reports whether the referenced listener still exists and is connected.
    [[nodiscard]] bool connected() const noexcept;

private:
    std::weak_ptr<Connection> m_connection;
};

// Queues typed events for dispatch to subscribers on the thread that owns the bus.
class EventBus final {
    using ListenerList = std::list<std::shared_ptr<Connection>>;
    using ListenerMap = std::unordered_map<EventTypeID, ListenerList>;

public:
    // Creates an event bus owned by the calling thread using the given options.
    explicit EventBus(Options options = {});
    // Shuts down the bus when its owner destroys it.
    ~EventBus();

    // Disables copy construction.
    EventBus(const EventBus&) = delete;
    // Disables copy assignment.
    EventBus& operator=(const EventBus&) = delete;
    // Disables move construction.
    EventBus(EventBus&&) = delete;
    // Disables move assignment.
    EventBus& operator=(EventBus&&) = delete;

    // The bus owns a decayed callback value: lvalues are copied; rvalues move.
    // Retain the returned handle for as long as the subscription is needed.
    // Registers a callback for the specified event type and returns its lifetime handle.
    template <typename Event, typename Callback>
        requires std::is_object_v<std::remove_cvref_t<Event>> &&
                 std::invocable<std::decay_t<Callback>&, const std::remove_cvref_t<Event>&> &&
                 std::constructible_from<std::decay_t<Callback>, Callback&&>
    [[nodiscard]] Subscription subscribe(Callback&& callback);

    // Copies or moves an event into the queue for dispatch on the owner thread.
    template <typename Event>
        requires std::is_object_v<std::remove_cvref_t<Event>> &&
                 std::constructible_from<std::remove_cvref_t<Event>, Event&&>
    [[nodiscard]] Post_result post(Event&& event);

    // Constructs an event from the supplied arguments and queues it.
    template <typename Event, typename... Args>
        requires std::is_object_v<std::remove_cvref_t<Event>> && requires(Args&&... args) { std::remove_cvref_t<Event>{std::forward<Args>(args)...}; }
    [[nodiscard]] Post_result emplace(Args&&... args);

    // Owner thread only. At most the queue length captured at entry is drained.
    // New posts are deferred to the next call, keeping feedback loops bounded.
    // Dispatches a bounded batch of queued events and returns dispatch statistics.
    [[nodiscard]] DispatchStats dispatch_pending(std::size_t max_events = std::numeric_limits<std::size_t>::max());

    // Owner thread only, outside dispatch, while open. A handler can throw; that
    // propagates just like a callback exception with no handler installed.
    // Replaces the handler used when a listener callback throws.
    [[nodiscard]] bool        set_error_handler(ErrorHandler handler);
    // Checks whether the calling thread owns dispatch.
    [[nodiscard]] bool        is_owner_thread() const noexcept;
    // Reports whether the bus has stopped accepting work.
    [[nodiscard]] bool        is_shutting_down() const noexcept;
    // Returns the current number of queued events.
    [[nodiscard]] std::size_t pending_count() const;

    // Stops acceptance and discards pending work. Does not wait for a callback
    // already selected on the owner thread. Keep the bus alive during all calls.
    // Closes the bus and discards queued work.
    void shutdown() noexcept;

private:
    // Registers a type-erased listener under its event type key.
    [[nodiscard]] Subscription add_listener(EventTypeID type, std::shared_ptr<Connection> connection);
    // Attempts to queue an owned event payload and reports the posting result.
    [[nodiscard]] Post_result  enqueue(std::unique_ptr<QueuedEvent> event);
    // Removes listener records whose subscription has been disconnected.
    void                       prune_disconnected();

    Options                                  m_options;
    const std::thread::id                    m_owner_thread;
    std::atomic_bool                         m_shutting_down{false};
    mutable std::mutex                       m_mutex;
    std::deque<std::unique_ptr<QueuedEvent>> m_queue;
    ListenerMap                              m_listeners;
    std::shared_ptr<const ErrorHandler>      m_error_handler;       // Protected by m_mutex.
    bool                                     m_dispatching = false; // Owner-thread access only.
};

template <typename Event, typename Callback>
    requires std::is_object_v<std::remove_cvref_t<Event>> && std::invocable<std::decay_t<Callback>&, const std::remove_cvref_t<Event>&> && std::constructible_from<std::decay_t<Callback>, Callback&&>
Subscription EventBus::subscribe(Callback&& callback) {
    using EventType = std::remove_cvref_t<Event>;
    using CallbackType = std::decay_t<Callback>;

    if (is_shutting_down())
        return {};

    // Construct user-owned state before acquiring an internal mutex.
    auto connection = std::make_shared<CallbackModel<EventType, CallbackType>>(std::forward<Callback>(callback));

    return add_listener(event_type_id<EventType>(), std::move(connection));
}

template <typename Event>
    requires std::is_object_v<std::remove_cvref_t<Event>> && std::constructible_from<std::remove_cvref_t<Event>, Event&&>
Post_result EventBus::post(Event&& event) {
    using EventType = std::remove_cvref_t<Event>;
    static_assert(std::is_nothrow_destructible_v<EventType>, "Queued event destructors must not throw");

    if (is_shutting_down())
        return Post_result::shutting_down;

    auto queued_event = std::make_unique<EventModel<EventType>>(std::in_place, std::forward<Event>(event));

    return enqueue(std::move(queued_event));
}

template <typename Event, typename... Args>
    requires std::is_object_v<std::remove_cvref_t<Event>> && requires(Args&&... args) { std::remove_cvref_t<Event>{std::forward<Args>(args)...}; }
Post_result EventBus::emplace(Args&&... args) {
    using EventType = std::remove_cvref_t<Event>;
    static_assert(std::is_nothrow_destructible_v<EventType>, "Queued event destructors must not throw");

    if (is_shutting_down())
        return Post_result::shutting_down;

    auto queued_event = std::make_unique<EventModel<EventType>>(std::in_place, std::forward<Args>(args)...);

    return enqueue(std::move(queued_event));
}

#endif // PROJECTSKYLAKE_EVENT_BUS_H
