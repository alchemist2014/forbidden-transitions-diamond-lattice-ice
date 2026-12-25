#!/bin/bash
cd /home/alpha/math-research/campaign-20261223
: > k7_chunks.txt
for ((s=0; s<480700; s+=2000)); do
  ./k7_chunked $s 2000 >> k7_chunks.txt
done
echo DONE >> k7_chunks.txt
