#!/bin/bash
cd /home/alpha/math-research/campaign-20261223
: > k7_dom_chunks.txt
for ((s=0; s<480700; s+=20000)); do
  ./k7_dom_chunked $s 20000 >> k7_dom_chunks.txt
done
echo DONE >> k7_dom_chunks.txt
