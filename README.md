# Bloom Filter Based Real-Time Malicious URL Blocking System

## 1. Project Overview

This project uses a **Bloom Filter** to efficiently manage a large-scale malicious URL blacklist and perform fast, real-time checks to determine whether a URL should be blocked.

A Bloom Filter is a probabilistic data structure that significantly reduces memory usage while allowing high-speed lookups.

The system is implemented in **C++** and can be built and tested with sample data provided.

---

## 2. Data Structure: Bloom Filter

- **Bit array**: m bits initialized to 0  
- **k hash functions**: Each URL is hashed k times, and corresponding bit positions are set to 1  
- **Query behavior**:
  - If all k hash positions are 1 → **"maybe exist"**
  - If any bit is 0 → **"definitely not exist"**
- **Characteristics**:
  - Allows **false positives**
  - **No false negatives**
  - **Deletion not supported**

---

## 3. How to Build & Run

### Build Instructions (Mac/Linux with CMake)

```bash
git clone repo
cd 2270_final
mkdir build
cd build
cmake ..
make
```

### Run the Program

```bash
./bloom_filter_cli --blacklist ../data/blacklist.txt --queries ../data/queries.txt --stats
```
(in the build directory)

### Available CLI Options

- `--blacklist <file>`: Path to the blacklist file
- `--queries <file>`: Path to the URL query file
- `--m <bits>`: Bit array size (default: 8,000,000)
- `--k <hashes>`: Number of hash functions (default: 7)
- `--normalize` / `--no-normalize`: Enable or disable URL normalization
- `--stats`: Print statistics
- `--simulate`: Simulate false positive rate
(run ./bloom_filter_cli --help for more ref)

### Sample Input Files

- `data/blacklist_sample.txt`: Sample blacklist URL list
- `data/queries_sample.txt`: Sample query URL list
- `data/blacklist.txt`: Dummy blacklist URL list
- `data/queries.txt`: Dummy query URL list

---

## 4. Example Output

```
Loaded 5 blacklist URLs into Bloom Filter.
Querying 6 URLs...
http://malicious.com: maybe
https://google.com: no
http://phishingsite.com: maybe
https://github.com: no
https://bad-domain.org/path?q=steal: maybe
http://unknownsite.net: no

Stats:
  Queries: 6
  Positives: 3
  Negatives: 3
```

---

## 5. False Positive Simulation

Simulate false positive rate with:

```bash
./bloom_filter_cli --blacklist ../data/blacklist.txt --simulate

(type - "check <url>" and enter or "quit")
ex) check bad-domain002.biz
```

Example output:

```
maybe (in blacklist): recommend second check
```

---

## 6. Notes

- Bloom Filters can result in false positives. It is recommended to verify suspicious URLs using a secondary method (e.g., database or external API).
- The system can be extended to include features like **Counting Bloom Filters** or **distributed deployment**.

---

## 7. References

- [Bloom Filter - Wikipedia](https://en.wikipedia.org/wiki/Bloom_filter)  
- [MurmurHash - GitHub](https://github.com/aappleby/smhasher)
