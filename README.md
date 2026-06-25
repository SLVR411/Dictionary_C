# Dictionary_C
An implementation of a dictionary in C 
I built a spell-checker that loads 140,000+ words into a hash table of 15,011 buckets — 
    a prime number, chosen deliberately to spread words evenly and avoid collisions. 
    Every lookup runs in near-constant time: hash the word, jump to the bucket, 
    walk a short linked list. The whole thing benchmarks load, check, and unload times 
    separately so you can see exactly where the cost is. Autocorrect isn't magic — 
    it's just a well-chosen data structure.
