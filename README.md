<div align="center">

# The Plazza
### Epitech - Concurrent C++ Programming | Year 2

![Language](https://img.shields.io/badge/language-C%2B%2B-blue?style=for-the-badge)
![Year](https://img.shields.io/badge/year-2025-lightgrey?style=for-the-badge)
![Grade](https://img.shields.io/badge/grade-4%2F4_tests-brightgreen?style=for-the-badge)

</div>

Pizza restaurant simulation combining multi-process and multi-threaded concurrency. A reception process takes orders from a shell, dispatches them to kitchen processes over Unix sockets, and each kitchen runs a pool of cook threads that prepare pizzas in parallel. Ingredient stock is shared among cooks and restocks on a timer.

## How it works

```
src/
  main.cpp
  Reception/
    AReception.cpp/hpp          base order dispatch logic
    KitchenManager.cpp/hpp      spawn/close kitchens, route orders
    KitchenConnection.cpp/hpp   Unix socket connection to one kitchen
    KitchenConnectionHandler    poll-based read from kitchen socket
    Shell/                      interactive order input
  Kitchens/
    Kitchen.cpp/hpp             kitchen process main loop
    CookPool.cpp/hpp            thread pool of Cook workers
    Cook.cpp/hpp                individual cook thread
    IngredientStock.cpp/hpp     shared ingredient store with mutex
    PizzaQueue.cpp/hpp          thread-safe pizza order queue
  common/
    Pizza.cpp/hpp               pizza type/size definitions
    communication/
      UnixSocket.cpp/hpp        Unix domain socket wrapper
      Poller.cpp/hpp            poll() abstraction
      ConnectionHandler.cpp/hpp read/write with message framing
    MessageBuffer.hpp           lock-free outgoing message buffer
    Logger.cpp/hpp              thread-safe logging
```

Reception and each kitchen run in separate processes. When a kitchen is needed, `KitchenManager` forks a child and passes a connected Unix socket fd. Orders arrive at reception, are encoded into binary messages, and sent to the appropriate kitchen over the socket. Kitchens send back status updates and completion messages the same way.

Inside each kitchen, `CookPool` holds N cook threads. Each `Cook` blocks waiting for a pizza from `PizzaQueue`, locks `IngredientStock` to consume ingredients, sleeps for the cooking duration (proportional to pizza size * `cookMul`), then sends a completion message through `MessageBuffer`. `IngredientStock` auto-restocks every `restockMs` milliseconds.

## Build & Run

```bash
make
./plazza <cookMul> <nbCooks> <restockMs>
```

Then type orders in the shell:
```
regina XXL x2;margarita L x1
status
```

## A few things worth noting

Inter-process communication uses Unix domain sockets with a `Poller` wrapper around `poll()` — the same abstraction is used on both the reception and kitchen sides, keeping the read loop uniform. `MessageBuffer` queues outgoing messages so cooks can enqueue completions without blocking on the socket write.

`Kitchen` tracks `_lastActive` to detect idle timeout: if no order arrives for a while, it shuts itself down and notifies reception. `KitchenManager` removes the dead connection and opens a new kitchen on the next order if needed.

`IngredientStock` uses a mutex per ingredient type rather than a single global lock, which lets cooks contend only when they need the same ingredient simultaneously.

---

Built as part of my Epitech curriculum (Promo 2028, Lyon).
Group project with Raphael Georget.
Check the rest of my projects at [github.com/FLOWleplusbeau](https://github.com/FLOWleplusbeau).
