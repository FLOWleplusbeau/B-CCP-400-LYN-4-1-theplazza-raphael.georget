# The Plazza 🍕

The Plazza is a distributed pizza restaurant simulation system implementing a multi-process, multi-threaded architecture for pizza ordering and kitchen management.

## Project Overview

This project simulates a pizza restaurant chain where:
- A **Reception** handles incoming orders from customers
- Multiple **Kitchens** (separate processes) cook pizzas in parallel
- Each kitchen has multiple **Cooks** (threads) working simultaneously
- **Ingredients** are managed with automatic restocking
- Real-time **Communication** between processes via Unix sockets

## Architecture

### Core Components

```
┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│    Reception    │    │    Kitchen 1    │    │    Kitchen 2    │
│   (Main Proc)   │◄──►│   (Process)     │    │   (Process)     │
│                 │    │                 │    │                 │
│  ┌───────────┐  │    │  ┌───────────┐  │    │  ┌───────────┐  │
│  │  Shell    │  │    │  │  Cook 1   │  │    │  │  Cook 1   │  │
│  │Interface  │  │    │  │ (Thread)  │  │    │  │ (Thread)  │  │
│  └───────────┘  │    │  ├───────────┤  │    │  ├───────────┤  │
│                 │    │  │  Cook 2   │  │    │  │  Cook 2   │  │
│  ┌───────────┐  │    │  │ (Thread)  │  │    │  │ (Thread)  │  │
│  │ Kitchen   │  │    │  └───────────┘  │    │  └───────────┘  │
│  │ Manager   │  │    │                 │    │                 │
│  └───────────┘  │    │  ┌───────────┐  │    │  ┌───────────┐  │
└─────────────────┘    │  │Ingredient │  │    │  │Ingredient │  │
                       │  │  Stock    │  │    │  │  Stock    │  │
                       │  └───────────┘  │    │  └───────────┘  │
                       └─────────────────┘    └─────────────────┘
```

### Process Architecture

#### Reception (Main Process)
- **Location**: `src/Reception/`
- **Purpose**: Order management and kitchen coordination
- **Components**:
  - `Shell`: Command-line interface for order input
  - `KitchenManager`: Manages kitchen processes and load balancing
  - `KitchenConnection`: Handles communication with individual kitchens

#### Kitchen (Child Processes)
- **Location**: `src/Kitchens/`
- **Purpose**: Pizza preparation and cooking
- **Components**:
  - `Kitchen`: Main kitchen process controller
  - `CookPool`: Thread pool managing cook workers
  - `Cook`: Individual cooking threads
  - `IngredientStock`: Thread-safe ingredient management
  - `PizzaQueue`: Thread-safe pizza order queue

### Threading Model

#### Reception Threading
- **Main Thread**: User interface and order processing
- **Communication Thread**: Asynchronous kitchen communication
- **Connection Threads**: Per-kitchen communication handlers

#### Kitchen Threading
- **Main Thread**: Process coordination and communication
- **Cook Threads**: Individual pizza preparation (configurable count)
- **Stock Thread**: Automatic ingredient restocking

### Communication System

The system uses **Unix Domain Sockets** for inter-process communication:

```
Reception Process                Kitchen Process
┌─────────────┐                 ┌─────────────┐
│ Kitchen     │    Unix Socket  │   Kitchen   │
│ Connection  │<───────────────>│   Process   │
│ Handler     │                 │             │
└─────────────┘                 └─────────────┘
```

**Message Types**:
- `ORDER <pizza_data>`: Send pizza order to kitchen
- `STATUS`: Request kitchen status
- `AVAILABILITY <count>`: Kitchen reports available cook slots

### Data Models

#### Pizza System
```cpp
enum PizzaType { Regina, Margarita, Americana, Fantasia };
enum PizzaSize { S, M, L, XL, XXL };
```

#### Ingredients
```cpp
enum Ingredient {
    DOUGH, TOMATO, GRUYERE, HAM, STEAK,
    MUSHROOM, EGGPLANT, GOATCHEESE, CHIEFLOVE
};
```

### Running the Application
```bash
./plazza <cookingTimeMultiplier> <numberOfCooks> <restockTimeMs>
```

**Parameters**:
- `cookingTimeMultiplier`: Cooking speed multiplier
- `numberOfCooks`: Cooks per kitchen
- `restockTimeMs`: Ingredient restock interval

### Order Format
```
<pizza_type> <pizza_size> x<quantity>; ...
```

**Example**:
```
regina M x2; margarita L x1; americana S x3
```

### Available Commands
- Pizza orders (as above)
- `status`: Display kitchen status
- `quit`/`exit`: Shutdown system

## Key Features

### Load Balancing
- Automatic kitchen spawning based on demand
- Order distribution to least busy kitchens
- Kitchen shutdown when idle

### Thread Safety
- Thread-safe ingredient stock management
- Atomic operations for cook availability
- Mutex-protected pizza queues

### Resource Management
- Automatic ingredient restocking
- Kitchen process lifecycle management
- Graceful shutdown handling

### Monitoring & Logging
- Real-time kitchen status updates
- Comprehensive logging system
- Pizza preparation tracking

### Unit Tests
```bash
./unit_tests
```

### Test Coverage
The project includes comprehensive test coverage for:
- Pizza data model serialization
- Reception order parsing
- Kitchen communication
- Thread safety mechanisms

## Design Patterns

### Architectural Patterns
- **Process Pool**: Dynamic kitchen process management
- **Thread Pool**: Cook worker threads
- **Producer-Consumer**: Order queue management
- **Observer**: Kitchen status monitoring

### Object-Oriented Design
- **Abstract Factory**: Pizza creation
- **Strategy**: Different cooking strategies
- **Command**: Order processing
- **Singleton**: Logger instance