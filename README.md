# Instance Generator

A small tool that creates synthetic (made-up) warehouse problems for the SLAP-PRP model.
Each run creates one text file that describes a warehouse and a list of customer orders.

## How to use

Make all instances at once:

```bash
bash generator/generate_all.sh
```

The files are saved in the `Instances/` folder.

Make one instance with your own settings:

```bash
cd generator
make
mkdir -p ../Instances
./generator <seed> <aisles> <slots> <orders> <items_per_order> <demand_type>
```

Example: `./generator 1 5 10 10 5 2`

To create other combinations, change the number lists in `generate_all.sh`.

## Parameters

| Parameter | Meaning |
|---|---|
| seed | Random seed. Different seeds give different versions (`_v1`, `_v2`, ...) |
| aisles | Number of aisles in the warehouse |
| slots | Number of slots on each side of an aisle |
| orders | Number of orders (pick lists) |
| items_per_order | Number of products in each order |
| demand_type | How popular the products are (see below) |

## What the code does

1. **Builds a warehouse.** It has a number of aisles, and each aisle has slots on both sides.
   Each slot holds one product, so the number of products is `2 x aisles x slots`.
2. **Sets the distances.** The distance between two aisles is 1, and the distance between two slots is 1.
3. **Creates orders.** Each order is a list of product numbers that a picker must collect.
   A product cannot appear twice in the same order.
4. **Decides product popularity** with the demand type:

| Demand type | Products 1–20% | Products 21–50% | Products 51–100% |
|---|---|---|---|
| 1 – Random | equal chance | equal chance | equal chance |
| 2 – Skewed | 50% of picks | 30% of picks | 20% of picks |
| 3 – Very skewed | 80% of picks | 15% of picks | 5% of picks |

5. **Writes a text file** with the name
   `SLAP-PRP_A<aisles>_B<slots>_O<orders>_I<items>_D<demand>_v<seed>.txt`.

## Output file format

```
5 10              <- aisles, slots
1 1               <- distance between aisles, distance between slots
100               <- number of products
10                <- number of orders
5 5 5 5 ...       <- number of items in each order
45 2 41 8 9       <- order 1 (product numbers)
38 93 23 33 48    <- order 2
...
```

## Limitations

- Every order has the same number of items.
- Distances are always 1.
- The warehouse is always completely full, with no empty slots.
- The skew percentages are fixed.
- Products have no size, weight or volume, so the tool creates no data for 3D bin packing.
- Demand type 1 uses the computer clock, so it gives different files on every run, even with the same seed.

These limits could be removed in future work, for example by adding varying order sizes,
custom distances, or product dimensions.
