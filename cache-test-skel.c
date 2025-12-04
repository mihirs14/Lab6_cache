/*
Mihir Sampath and Shreyas Rajesh
ECE 154A - Fall 2025
Lab 6 - Mystery Caches


Mystery Cache Geometries:
mystery0:
    block size = 64 bytes
    cache size = 4096 kilo-bytes
    associativity = 16
mystery1:
    block size = 4 bytes
    cache size = 4 kilo-bytes
    associativity = 1
mystery2:
    block size = 32 bytes
    cache size = 4 kilo-bytes
    associativity = 128
*/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "mystery-cache.h"

/* 
   Returns the size (in B) of the cache
*/
int get_cache_size(int block_size) 
{
    int final = block_size; //We initialize, or "guess" the size of the cache to be 1 block
    while (1) 
    {
        flush_cache(); //flush the cache to get rid of everything, every iteration 

        for (int i = 0; i <= final; i += block_size) { //We are incrementing i by block size
            access_cache(i); //We have to load all the blocks in the cache again since we flushed at the begginning. 
        }

        
        if (!access_cache(0)) { //We check if the first block (0) is still a hit, if it is a miss then we know that it was evicted because i in access_cache(i) exceeded the maximum address. It was then replace whatever is in address 0 with address i because of LRU
            break; 
        }

        final = final * 2; //We double our "guess" cache size because we assume it is power of 2
    }

    return final;
}



/*
   Returns the associativity of the cache
*/
int get_cache_assoc(int size) 
{
  int assoc = 1; //Initialize lowest possible association of 1

  while(1)
  {
    flush_cache(); //flush the cache to get rid of everything every iteration
    for(int i = 0; i <= assoc; i++) //After flushing we need to reload the cache. In this forloop we are incrementing by cache size because 0, cache_size, 2*cache_size, all map to the same set
    {
      access_cache(i * size); //We are loading all the blocks that map to the same set
    }
    if(!access_cache(0)) //Every iteration we check if the first block still matches address 0. If it doesn't then we know it has been replaced because there are no more empty blocks left in the set to fill. Therefore we know we have it the number of ways in the set
    {
      break;
    }
    assoc++; //This is our number of ways. We increment this by 1 every iteration. In the for loop above we are filling the cache for all the blocks with stepping size cache_size until a limit which is the numebr of ways
  }
  return assoc; //Once we've exited the while loop our number of ways is stored

}

/*
   Returns the size (in B) of each block in the cache.
*/
int get_block_size() 
{
  
  flush_cache(); //We start by flushing the cache

  addr_t address = 0; 
  access_cache(address); //We then access the 0 address in the cache to load the first block
  address++; //We make the address 1 so the while loop can start at the correct address

  while (access_cache(address)) //As we keep incremementing the address, when we get a miss, we will exit for while loop
  {
    address++; //Increments address by 1 byte
  }

  return address; //If we exit the while loop we know that, that address was not in the block as we've reached the max. Since we started at 0 for the address and increment by 1 byte, we know that the maximum/block size is just the address in bytes.
  
}

int main(void) 
{
  int size;
  int assoc;
  int block_size;
  
  cache_init(0,0);
  
  block_size = get_block_size();
  size = get_cache_size(block_size);
  assoc = get_cache_assoc(size);


  printf("Cache size: %d bytes\n",size);
  printf("Cache associativity: %d\n",assoc);
  printf("Cache block size: %d bytes\n",block_size);
  
  return EXIT_SUCCESS;
}
