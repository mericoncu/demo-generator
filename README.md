# Instance generator

Creates SLAP-PRP instance files (`.txt`).

## Make all instances
```bash
cd generator
bash generate_all.sh
```
The files go into the `Instances/` folder at the top of the repo.

## Make one instance
```bash
cd generator
make
mkdir -p ../Instances
./generator 1 5 10 10 5 2
```

The 6 numbers, in order:

1. **seed**: random seed, also the version number (`_v1`)
2. **aisles**: number of aisles
3. **slots**: slots per aisle (total items = 2 x aisles x slots)
4. **orders**: number of pick lists
5. **items per order**: items in each pick list
6. **demand type**: 1 = random, 2 = skewed (50/30/20), 3 = more skewed (80/15/5)

Note: demand type 1 uses the clock, so it gives different files on each run.
