# 🔗 URL Shortener in C++

A simple backend URL shortener system built in **C++** using `cpp-httplib`.  
It supports URL shortening, redirection, basic analytics, and link management.

---

## 🚀 Features

- 🔹 Shorten long URLs
- 🔹 Custom alias support (`/shorten?alias=yourname`)
- 🔹 Fast redirection (`GET /{code}`)
- 🔹 Search URLs (`/search`)
- 🔹 List all URLs (`/list`)
- 🔹 Delete URLs (`/delete/{code}`)
- 🔹 Persistent storage using files
- 🔹 Base62 encoding for short codes

---

## 🛠️ Technologies Used

- **C++**
- **cpp-httplib (httplib.h)** – lightweight HTTP server
- **unordered_map** – in-memory storage
- **File I/O** – persistence (`urls.txt`, `id.txt`)

---


---

## ⚙️ How to Run

### 1. Compile
```bash
g++ main.cpp -o server -pthread
./server
http://localhost:8080
```

