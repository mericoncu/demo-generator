#!/bin/bash
# Builds the generator and creates all instances in ../Instances/
cd "$(dirname "$0")"
make || exit 1
mkdir -p ../Instances
for v in 1 2 3; do
for a in 5 10 20; do
for s in 10 50; do
for l in 10 30 50; do
for i in 5 20 50; do
for d in 1 2 3; do
	./generator $v $a $s $l $i $d > /dev/null
done; done; done; done; done; done
echo "Done. Files are in the Instances folder."
