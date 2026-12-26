<div align="center">

# Multithreaded C++ Web Server

**A lightweight, concurrent HTTP/1.1 web server built from scratch in C++17 featuring a custom Thread Pool, thread-safe LRU Cache, and a live interactive backend visualizer.**

[![C++17](https://img.shields.io/badge/C%2B%2B-17-6495ED?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Docker](https://img.shields.io/badge/Docker-Ready-38BDF8?style=flat-square&logo=docker&logoColor=white)](https://www.docker.com/)
[![License: MIT](https://img.shields.io/badge/License-MIT-6EE7B7?style=flat-square)](LICENSE)

[Live Demo](YOUR-LIVE-LINK) • [Architecture](#architecture) • [Quick Start](#quick-start)

</div>

---

## Overview

This project demonstrates how modern web servers handle multiple clients concurrently without blocking. Instead of spawning a new OS thread for every incoming connection, the server pre-allocates a fixed **Thread Pool** and serves repeated static assets directly from RAM using a thread-safe **LRU (Least Recently Used) Cache**.

### Key Features

- **Custom TCP Socket Server:** Built directly on raw Winsock2 (Windows) and POSIX sockets (Linux/Docker).
- **Thread Pool (`thread_pool.h`):** Pre-creates worker threads synchronized with `std::mutex` and `std::condition_variable` to eliminate thread-creation overhead.
- **Thread-Safe LRU Cache (`cache.h`):** $O(1)$ lookups and evictions using `std::unordered_map` + `std::list`, exposing `X-Cache: HIT / MISS` headers.
- **Live Backend Visualizer (`public/index.html`):** Interactive dashboard to trace request lifecycles, inspect real C++ worker `thread_id`s, test cache hits, and fire 8 concurrent burst requests.

---

## Architecture

```mermaid
flowchart LR
    A[Client / Browser] -->|HTTP Request| B[Main Thread<br/>accept loop]
    B -->|Enqueue Socket| C[(Task Queue<br/>Mutex Protected)]
    C -->|Assign Task| D[Worker Thread Pool<br/>4 Threads]
    D -->|Check RAM| E{LRU Cache}
    E -->|HIT| F[Return Cached Response]
    E -->|MISS| G[Read Disk & Cache]
    G --> F
    F -->|HTTP/1.1 Response| A
```

---

## Project Structure

```text
multithreaded-web-server/
├── src/
│   ├── main.cpp           # TCP socket setup, bind, listen, and accept loop
│   ├── thread_pool.h      # Worker threads, task queue, mutex & condition_variable
│   ├── cache.h            # Thread-safe in-memory LRU cache
│   └── http_handler.h     # HTTP request parser, /api/status route, & static file server
├── public/
│   └── index.html         # Interactive live backend visualizer
├── Dockerfile             # Container setup for cloud deployment
└── README.md
```

---

## API & Endpoints

| Endpoint             | Method | Description                                              | Cache Behavior                                     |
| :------------------- | :----- | :------------------------------------------------------- | :------------------------------------------------- |
| `/` or `/index.html` | `GET`  | Serves the live backend visualizer dashboard             | `MISS` on first load, `HIT` on subsequent requests |
| `/api/status`        | `GET`  | Returns JSON with server status and handling `thread_id` | `BYPASS` (always dynamic)                          |

---

## Quick Start

### 1. Clone the Repository

```bash
git clone [https://github.com/](https://github.com/)<YOUR-USERNAME>/multithreaded-web-server.git
cd multithreaded-web-server
```

### 2. Compile & Run

**Linux / macOS / WSL:**

```bash
g++ -O2 -std=c++17 -pthread src/main.cpp -o server
./server
```

**Windows (MinGW-w64 POSIX):**

```powershell
g++ -O2 -std=c++17 -static src/main.cpp -o server.exe -lws2_32
.\server.exe
```

### 3. Open in Browser

Visit **`http://127.0.0.1:8080`** to interact with the live visualizer.

---

## Deployment (Docker / Render)

This repository includes a `Dockerfile` and reads the `PORT` environment variable automatically.

1. Push this repository to GitHub.
2. Create a new **Web Service** on [Render](https://render.com) connected to your repo.
3. Select **Docker** as the runtime and deploy.<div align="center">

# Multithreaded C++ Web Server

**A lightweight, concurrent HTTP/1.1 web server built from scratch in C++17 featuring a custom Thread Pool, thread-safe LRU Cache, and a live interactive backend visualizer.**

[![C++17](https://img.shields.io/badge/C%2B%2B-17-6495ED?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Docker](https://img.shields.io/badge/Docker-Ready-38BDF8?style=flat-square&logo=docker&logoColor=white)](https://www.docker.com/)
[![Live Demo](https://img.shields.io/badge/Live-Render-6EE7B7?style=flat-square&logo=render&logoColor=11161d)](https://multithreaded-web-server.onrender.com/)

[Live Demo](https://multithreaded-web-server.onrender.com/) • [Architecture](#architecture) • [Quick Start](#quick-start)

</div>

---

## Overview

This project demonstrates how modern web servers handle multiple clients concurrently without blocking. Instead of spawning a new OS thread for every incoming connection, the server pre-allocates a fixed **Thread Pool** and serves repeated static assets directly from RAM using a thread-safe **LRU (Least Recently Used) Cache**.

### Key Features

- **Custom TCP Socket Server:** Built directly on raw Winsock2 (Windows) and POSIX sockets (Linux/Docker).
- **Thread Pool (`thread_pool.h`):** Pre-creates worker threads synchronized with `std::mutex` and `std::condition_variable` to eliminate thread-creation overhead.
- **Thread-Safe LRU Cache (`cache.h`):** $O(1)$ lookups and evictions using `std::unordered_map` + `std::list`, exposing `X-Cache: HIT / MISS` headers.
- **Live Backend Visualizer (`public/index.html`):** Interactive dashboard to trace request lifecycles, inspect real C++ worker `thread_id`s, test cache hits, and fire 8 concurrent burst requests.

---

## Architecture

```mermaid
flowchart LR
    A[Client / Browser] -->|HTTP Request| B[Main Thread<br/>accept loop]
    B -->|Enqueue Socket| C[(Task Queue<br/>Mutex Protected)]
    C -->|Assign Task| D[Worker Thread Pool<br/>4 Threads]
    D -->|Check RAM| E{LRU Cache}
    E -->|HIT| F[Return Cached Response]
    E -->|MISS| G[Read Disk & Cache]
    G --> F
    F -->|HTTP/1.1 Response| A
```

---

## Project Structure

```text
multithreaded-web-server/
├── src/
│   ├── main.cpp           # TCP socket setup, bind, listen, and accept loop
│   ├── thread_pool.h      # Worker threads, task queue, mutex & condition_variable
│   ├── cache.h            # Thread-safe in-memory LRU cache
│   └── http_handler.h     # HTTP request parser, /api/status route, & static file server
├── public/
│   └── index.html         # Interactive live backend visualizer
├── Dockerfile             # Container setup for cloud deployment
└── README.md
```

---

## API & Endpoints

| Endpoint             | Method | Description                                              | Cache Behavior                                     |
| :------------------- | :----- | :------------------------------------------------------- | :------------------------------------------------- |
| `/` or `/index.html` | `GET`  | Serves the live backend visualizer dashboard             | `MISS` on first load, `HIT` on subsequent requests |
| `/api/status`        | `GET`  | Returns JSON with server status and handling `thread_id` | `BYPASS` (always dynamic)                          |

---

## Quick Start

### 1. Clone the Repository

```bash
git clone [https://github.com/](https://github.com/)<saurabh-glitch-bit>/multithreaded-web-server.git
cd multithreaded-web-server
```

### 2. Compile & Run

**Linux / macOS / WSL:**

```bash
g++ -O2 -std=c++17 -pthread src/main.cpp -o server
./server
```

**Windows (MinGW-w64 POSIX):**

```powershell
g++ -O2 -std=c++17 -static src/main.cpp -o server.exe -lws2_32
.\server.exe
```

### 3. Open in Browser

Visit **`http://127.0.0.1:8080`** to interact with the live visualizer, or try the live deployment at **[multithreaded-web-server.onrender.com](https://multithreaded-web-server.onrender.com/)**.

---

## Deployment (Docker / Render)

This repository includes a `Dockerfile` and reads the `PORT` environment variable automatically.

1. Push this repository to GitHub.
2. Create a new **Web Service** on [Render](https://render.com) connected to your repo.
3. Select **Docker** as the runtime and deploy.
