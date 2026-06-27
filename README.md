# Speller — Hash Table Spell Checker in C

**Load a dictionary of 140,000+ words into a custom hash table and spell-check a text file, reporting misspellings and timing each phase.**

## The Problem

A spell checker is only useful if it's fast. Loading 140k words and checking every word in a novel must happen in well under a second — which requires O(1) average-case lookup via a hash table, not a linear scan.

## What It Does

Implements four functions for the CS50 `speller.c` harness:
- `load` — reads the dictionary file and inserts each word into a hash table as a linked-list node
- `hash` — maps a word to a bucket index (polynomial rolling hash over the first 5 characters, base 26, mod 26⁵ = 11,881,376 buckets)
- `check` — lowercases the query and traverses the matching bucket's linked list
- `unload` — frees all allocated nodes using a flat tracker array

## Tech Stack

`C` · Hash table (chaining) · Linked lists · `malloc` / `free`

## The Hard Part

Choosing the hash function and bucket count. With 26⁵ = 11.8M buckets, the load factor for 140k words is ~0.012 — nearly every bucket has 0 or 1 word, making `check` O(1) in practice. The polynomial hash `Σ (char[i] - 'a') × 26^i` over the first 5 characters spreads words well since prefixes vary. A simpler hash (e.g., first letter only → 26 buckets) gives ~5,400 words per bucket and turns check into an O(n) scan.

## How to Run

```bash
make speller
./speller texts/holmes.txt
```

---
*CS50x — Week 5: Data Structures*
