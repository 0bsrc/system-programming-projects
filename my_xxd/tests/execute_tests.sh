#!/bin/bash

# You need to have xxd installed.

for size in $(seq 1 64); do
	for group in $(seq 1 16); do
		
		if (( group <= size )); then
			
			for len in $(seq 0 70); do
				../my_xxd -c "$size" -g "$group" -l "$len" "test_files/test_$len.bin" > /dev/null || {
					echo "\nFAILED: size=$size group=$group len=$len"
				}

				# Expected value
				diff <(../my_xxd "test_files/test_$len.bin") <(xxd "test_files/test_$len.bin") -q > /dev/null
				status=$?

				case "$status" in
					0) ;;
					1) 
						echo "xxd and my_xxd gave different results : size=$size group=$group len=$len"
						echo "Differences info are inside differences.patch"
						diff -u -L "my_xxd" -L "xxd" <(../my_xxd test_files/test_$len.bin) <(xxd test_files/test_$len.bin) > differences.patch
						exit 1
						;;
					*) 
						echo "Errors while running the 'diff' command for comparing xxd and my_xxd output : size=$size group=$group len=$len"
						exit 1
						;;
				esac

				# Redirect the output to null (/dev/null, that discards data)
				# If there are errors it will share the specific command options passed that caused the error.
			done

		fi

	done
done

echo "Stress test completed successfully."


