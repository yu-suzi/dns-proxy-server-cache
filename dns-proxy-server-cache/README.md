# Multi-stage DNS Resolving System with Proxy Cache

**Computer Networks Laboratory Project | Indian Institute of Technology Guwahati**

A multi-stage DNS resolution system implemented in C++ that simulates real-world DNS lookup using a client, proxy server, and DNS server architecture. The proxy incorporates a FIFO cache to reduce repeated DNS lookups and improve response efficiency.

---

# Overview

The Domain Name System (DNS) translates human-readable domain names into IP addresses and vice versa. In real-world networks, DNS resolution often involves multiple stages and caching mechanisms to reduce lookup latency.

This project implements a simplified multi-stage DNS resolving system consisting of three independent applications:

- Client
- Proxy Server
- DNS Server

The proxy server maintains a fixed-size cache and communicates with the DNS server whenever the requested record is unavailable locally.

This project was completed as part of the **Computer Networks Laboratory** at **IIT Guwahati**.

---

# Objectives

- Understand DNS resolution workflow.
- Implement client-server communication using TCP sockets.
- Design a proxy-based DNS resolver.
- Implement DNS caching using FIFO replacement.
- Explore socket programming and network protocol implementation.

---

# System Architecture

```text
              +----------------+
              |     Client     |
              +----------------+
                      |
                TCP Connection
                      |
                      ▼
              +----------------+
              |  Proxy Server  |
              +----------------+
              |   FIFO Cache   |
              +----------------+
                      |
                TCP Connection
                      |
                      ▼
              +----------------+
              |   DNS Server   |
              +----------------+
                      |
                 DNS Database
```

---

# Features

- Multi-stage DNS resolution
- Client → Proxy → DNS architecture
- TCP socket communication
- Domain → IP lookup
- IP → Domain lookup
- Fixed-size proxy cache
- FIFO cache replacement
- Graceful connection handling
- Shared message protocol

---

# Repository Structure

```text
dns-proxy-server-cache/

├── README.md
├── .gitignore
│
├── src/
│   ├── client_app.cpp
│   ├── proxy_app.cpp
│   ├── dns_app.cpp
│   ├── socket_utils.cpp
│   ├── socket_utils.h
│   ├── input_utils.cpp
│   ├── input_utils.h
│   └── Makefile
│
├── config/
│   ├── dns_config.txt
│   └── dns_records.txt
│
└── screenshots/
```

---

# Communication Flow

```
Client
   │
   │  DNS Query
   ▼
Proxy Server
   │
   ├── Cache Hit
   │      │
   │      ▼
   │   Return Result
   │
   └── Cache Miss
           │
           ▼
      DNS Server
           │
      Database Lookup
           │
           ▼
     Return Response
           │
           ▼
   Cache Update (FIFO)
           │
           ▼
         Client
```

---

# Cache Design

The proxy server stores **exactly three DNS mappings**.

- Every request is first checked against the local cache.
- Cache hits immediately return the stored result.
- Cache misses are forwarded to the DNS server.
- Successful responses are inserted into the cache.
- When the cache becomes full, the oldest entry is removed using the **FIFO (First-In, First-Out)** replacement policy.

---

# Request Types

| Type | Description |
|------|-------------|
| Type 1 | Domain Name → IP Address |
| Type 2 | IP Address → Domain Name |

---

# Response Types

| Type | Description |
|------|-------------|
| Type 3 | Successful lookup |
| Type 4 | Entry not found |

---

# Technologies Used

- C++
- TCP Socket Programming
- Linux / WSL
- Makefile

---

# Build

```bash
make clean
make
```

---

# Run

### Terminal 1

```bash
./dns_app 9002
```

### Terminal 2

```bash
./proxy_app 9001
```

### Terminal 3

```bash
./client_app 127.0.0.1 9001
```

---

# Concepts Explored

- DNS Resolution
- Proxy Servers
- TCP Socket Programming
- Client-Server Architecture
- Network Protocol Design
- DNS Caching
- FIFO Cache Replacement
- Message Serialization

---

# Learning Outcomes

Through this project, I gained practical experience in designing networked applications using TCP sockets and implementing a multi-stage communication system. Developing the proxy cache provided insight into how caching improves performance, while implementing the client-proxy-server workflow strengthened my understanding of distributed communication and application-layer protocol design.

---

# My Contributions

This repository represents a collaborative Computer Networks Laboratory project completed as part of a team at IIT Guwahati.

My contributions included:

- Implementing networking components of the DNS resolution workflow.
- Debugging socket communication between the client, proxy, and DNS server.
- Testing cache behaviour and request handling.
- Validating protocol correctness and application functionality.

---

# Future Improvements

Potential enhancements include:

- LRU cache replacement
- Configurable cache size
- Concurrent client handling
- DNS over UDP support
- Thread-safe proxy server
- Performance benchmarking

---

# Acknowledgements

Developed as part of the **Computer Networks Laboratory** at the **Indian Institute of Technology Guwahati**.

---

# License

This repository is shared for educational and academic portfolio purposes.# DNS Proxy Server with Caching
