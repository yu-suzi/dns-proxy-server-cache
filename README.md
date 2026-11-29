# Multi-stage DNS Resolving System with Proxy Cache

**Computer Networks Laboratory Project | Indian Institute of Technology Guwahati**

A multi-stage DNS resolution system implemented in C++ that simulates real-world DNS lookup using a client, proxy server, and DNS server architecture. The proxy incorporates a FIFO cache to reduce repeated DNS lookups and improve response efficiency.

---

# Overview

The Domain Name System (DNS) translates human-readable domain names into IP addresses and vice versa. In practical networking environments, DNS resolution involves multiple stages and caching mechanisms to reduce lookup latency and improve performance.

This project implements a simplified multi-stage DNS resolving system consisting of three independent applications:

- Client
- Proxy Server
- DNS Server

The proxy server maintains a fixed-size cache and communicates with the DNS server whenever the requested record is unavailable locally.

This project was completed as part of the **Computer Networks Laboratory** at the **Indian Institute of Technology Guwahati**.

---

# Objectives

- Understand DNS resolution workflow
- Implement client-server communication using TCP sockets
- Design a proxy-based DNS resolver
- Implement DNS caching using FIFO replacement
- Explore socket programming and network protocol implementation

---

# Features

- Multi-stage DNS resolution
- Client → Proxy → DNS Server architecture
- TCP socket communication
- Domain → IP lookup
- IP → Domain lookup
- Fixed-size proxy cache
- FIFO cache replacement
- Graceful connection handling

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
                  DNS Records File
```

---

# Communication Flow

```text
Client
   │
   │  DNS Query
   ▼
Proxy Server
   │
   ├── Cache Hit
   │      │
   │      ▼
   │   Return Cached Result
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
      Update Cache
           │
           ▼
         Client
```

---

# Cache Design

The proxy server maintains a fixed-size cache that stores recently resolved DNS mappings.

The workflow is:

1. Check whether the requested entry exists in the cache.
2. If present, immediately return the cached response.
3. Otherwise, forward the request to the DNS server.
4. Store the received response in the cache.
5. If the cache is full, replace the oldest entry using the FIFO (First-In, First-Out) replacement policy.

---

# Technologies Used

- C++
- TCP Socket Programming
- Linux
- Makefile

---

# Building the Project

```bash
make clean
make
```

---

# Running the Project

Start the DNS server:

```bash
./dns_app 9002
```

Start the proxy server:

```bash
./proxy_app 9001
```

Start the client:

```bash
./client_app 127.0.0.1 9001
```

---

# Concepts Explored

- DNS Resolution
- TCP Socket Programming
- Proxy Servers
- DNS Caching
- Client-Server Architecture
- FIFO Cache Replacement
- Network Protocol Design

---

# Learning Outcomes

Through this project, I gained practical experience in designing networked applications using TCP sockets and implementing a multi-stage communication system.

Developing the proxy cache strengthened my understanding of caching strategies and network performance optimization, while implementing communication between the client, proxy, and DNS server deepened my understanding of distributed systems and application-layer protocols.

This project further strengthened my interest in Computer Networks and Systems programming.

---

# My Contributions

This repository represents a collaborative Computer Networks Laboratory project completed as part of a team at IIT Guwahati.

My contributions included:

- Implementing components of the DNS resolution workflow.
- Debugging socket communication.
- Testing cache behaviour and request handling.
- Validating protocol correctness.
- Collaborating on implementation and integration.

---

# Future Improvements

Potential enhancements include:

- LRU Cache Replacement
- Configurable Cache Size
- Concurrent Client Handling
- DNS over UDP Support
- Performance Benchmarking
- Thread-safe Proxy Server

---

# Acknowledgements

Developed as part of the **Computer Networks Laboratory** at the **Indian Institute of Technology Guwahati**.

---

# License

This repository is shared for educational and academic portfolio purposes.
