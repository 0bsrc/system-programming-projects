#!/bin/bash

for n in $(seq 0 70); do
	mkdir -p test_files
	head -c "$n" /dev/urandom > "test_files/test_$n.bin"
done

# Generate 71 files, each with a specific number of bytes (from 0 to 70)
# /dev/urandom output random bytes (from 0 to 255) randomly until the commands stop reading.
