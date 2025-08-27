# 🧩 C++ to JSON Translator  

---

## 📖 About  

This project implements a **C++ program that converts STL containers into JSON format**.  
It handles nested and mixed data structures (e.g., vectors of maps, maps of arrays) through recursion, producing **standards-compliant JSON output**.It is built from scratch without third-party libraries, focusing on **data structures, recursion, and serialization logic**.

Designed with modularity and efficiency in mind, it highlights practical usage of **data structures, serialization, and parsing techniques**.  


---


## 📂 Features  
- - **Serialization of STL containers**  
  - Supports `std::map`, `std::vector`, arrays, and nested combinations.  
- **Recursive handling of complex structures**  
  - Converts deeply nested containers to valid JSON.  
- **Standards-compliant JSON output**  
  - Follows proper formatting for objects, arrays, keys, and values.  
- **Extensible modular design**  
  - Easy to add support for new data types or containers.  
- **Memory-efficient implementation**  
  - Built in modern C++ with a focus on safety and clarity.   

---

## 🛠️ Setup & Run  

1. Clone and run the repository:  
   ```bash
   git clone https://github.com/antoniakras/cpp-to-json.git
   cd cpp-to-json
   g++ -o run <testfile.cpp>
   ./run


2.Example output:
```bash
{
  "name": "Alice",
  "age": 25,
  "scores": [95, 87, 78],
  "settings": {
    "theme": "dark",
    "notifications": true
  }
}

