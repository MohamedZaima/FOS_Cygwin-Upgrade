
#include <inc/lib.h>

// malloc()
//	This function use BEST FIT strategy to allocate space in heap
//  with the given size and return void pointer to the start of the allocated space

//	To do this, we need to switch to the kernel, allocate the required space
//	in Page File then switch back to the user again.
//
//	We can use sys_allocateMem(uint32 virtual_address, uint32 size); which
//		switches to the kernel mode, calls allocateMem(struct Env* e, uint32 virtual_address, uint32 size) in
//		"memory_manager.c", then switch back to the user mode here
//	the allocateMem function is empty, make sure to implement it.


//==================================================================================//
//============================ REQUIRED FUNCTIONS ==================================//
//==================================================================================//
int free_kheap_frames1[20000] = {};
int free_kheap_frames2[20000] = {};
int free_kheap_frames3[20000] = {};
int free_kheap_frames4[20000] = {};
int free_kheap_frames5[20000] = {};
int free_kheap_frames6[20000] = {};
int free_kheap_frames7[11072] = {};
int va_frames_used1[20000] = {};
int va_frames_used2[20000] = {};
int va_frames_used3[20000] = {};
int va_frames_used4[20000] = {};
int va_frames_used5[20000] = {};
int va_frames_used6[20000] = {};
int va_frames_used7[11072] = {};
void* malloc(uint32 size)
{
	//TODO: [PROJECT 2025 - MS2 - [2] User Heap] malloc() [User Side]
	// Write your code here, remove the panic and write your code
	//panic("malloc() is not implemented yet...!!");

	uint32 needed_pages = ROUNDUP(size,PAGE_SIZE)/PAGE_SIZE;
	uint32 best_start_va = 0;
	USER_HEAP_START;
	USER_HEAP_MAX;
	int best_size=9999999;
	int best_index = -1;
	int current_size = 0;
	int i=0;
	for(;i<131072;i++)
	{
		int isused;
		if(i<20000)
			isused = free_kheap_frames1[i];
		else if(i<40000)
			isused = free_kheap_frames2[i-20000];
		else if(i<60000)
			isused = free_kheap_frames3[i-40000];
		else if(i<80000)
			isused = free_kheap_frames4[i-60000];
		else if(i<100000)
			isused = free_kheap_frames5[i-80000];
		else if(i<120000)
			isused = free_kheap_frames6[i-100000];
		else
			isused = free_kheap_frames7[i-120000];
		if(isused == 1 && current_size == 0)
			continue;
		else if(isused == 1 && current_size != 0)
		{
			if(current_size >= needed_pages && current_size < best_size)
			{
				best_size = current_size;
				best_start_va = USER_HEAP_START + ((i - current_size) * PAGE_SIZE);
				best_index = i - current_size;
			}
			current_size = 0;
			continue;
		}
		else
			current_size++;

	}
	if(current_size >= needed_pages && current_size < best_size)
		{
			best_size = current_size;
			best_start_va = USER_HEAP_START + ((i - current_size) * PAGE_SIZE);
			best_index = i - current_size;
		}
	if(best_start_va < USER_HEAP_START || best_start_va >= USER_HEAP_MAX) {
	        return NULL;
	    }
	if(best_index == -1 )
		return NULL;
	else
	{

		if(best_index <20000)
		    va_frames_used1[best_index] = needed_pages;
		else if(best_index <40000)
		    va_frames_used2[best_index-20000] = needed_pages;
		else if(best_index <60000)
		    va_frames_used3[best_index-40000] = needed_pages;
		else if(best_index <80000)
		    va_frames_used4[best_index-60000] = needed_pages;
		else if(best_index <100000)
		    va_frames_used5[best_index-80000] = needed_pages;
		else if(best_index <120000)
		    va_frames_used6[best_index-100000] = needed_pages;
		else
		    va_frames_used7[best_index-120000] = needed_pages;

		for(int j = 0; j < needed_pages;j++)
		{
			if(best_index + j >= 131072)
				return NULL;
			if(best_index + j <20000)
				free_kheap_frames1[best_index + j] = 1;
			else if(best_index + j <40000)
				free_kheap_frames2[best_index + j - 20000] = 1;
			else if(best_index + j <60000)
				free_kheap_frames3[best_index + j - 40000] = 1;
			else if(best_index + j <80000)
				free_kheap_frames4[best_index + j - 60000] = 1;
			else if(best_index + j <100000)
				free_kheap_frames5[best_index + j - 80000] = 1;
			else if(best_index + j <120000)
				free_kheap_frames6[best_index + j - 100000] = 1;
			else
				free_kheap_frames7[best_index + j - 120000] = 1;
		}
		sys_allocateMem(best_start_va, size);
		return (void*)best_start_va;
	}
	// Steps:
	//	1) Implement BEST FIT strategy to search the heap for suitable space
	//		to the required allocation size (space should be on 4 KB BOUNDARY)
	//	2) if no suitable space found, return NULL
	//	 Else,
	//	3) Call sys_allocateMem to invoke the Kernel for allocation
	// 	4) Return pointer containing the virtual address of allocated space,
	//

	//This function should find the space of the required range
	// ******** ON 4KB BOUNDARY ******************* //

	//Use sys_isUHeapPlacementStrategyBESTFIT() to check the current strategy

	//change this "return" according to your answer
}

void* smalloc(char *sharedVarName, uint32 size, uint8 isWritable)
{
	// Write your code here, remove the panic and write your code
	panic("smalloc() is not required...!!");

	// Steps:
	//	1) Implement BEST FIT strategy to search the heap for suitable space
	//		to the required allocation size (space should be on 4 KB BOUNDARY)
	//	2) if no suitable space found, return NULL
	//	 Else,
	//	3) Call sys_createSharedObject(...) to invoke the Kernel for allocation of shared variable
	//		sys_createSharedObject(): if succeed, it returns the ID of the created variable. Else, it returns -ve
	//	4) If the Kernel successfully creates the shared variable, return its virtual address
	//	   Else, return NULL

	//This function should find the space of the required range
	// ******** ON 4KB BOUNDARY ******************* //

	//Use sys_isUHeapPlacementStrategyBESTFIT() to check the current strategy

	//change this "return" according to your answer
	return 0;
}

void* sget(int32 ownerEnvID, char *sharedVarName)
{
	// Write your code here, remove the panic and write your code
	panic("sget() is not required ...!!");

	// Steps:
	//	1) Get the size of the shared variable (use sys_getSizeOfSharedObject())
	//	2) If not exists, return NULL
	//	3) Implement BEST FIT strategy to search the heap for suitable space
	//		to share the variable (should be on 4 KB BOUNDARY)
	//	4) if no suitable space found, return NULL
	//	 Else,
	//	5) Call sys_getSharedObject(...) to invoke the Kernel for sharing this variable
	//		sys_getSharedObject(): if succeed, it returns the ID of the shared variable. Else, it returns -ve
	//	6) If the Kernel successfully share the variable, return its virtual address
	//	   Else, return NULL
	//

	//This function should find the space for sharing the variable
	// ******** ON 4KB BOUNDARY ******************* //

	//Use sys_isUHeapPlacementStrategyBESTFIT() to check the current strategy

	//change this "return" according to your answer
	return 0;
}

// free():
//	This function frees the allocation of the given virtual_address
//	To do this, we need to switch to the kernel, free the pages AND "EMPTY" PAGE TABLES
//	from page file and main memory then switch back to the user again.
//
//	We can use sys_freeMem(uint32 virtual_address, uint32 size); which
//		switches to the kernel mode, calls freeMem(struct Env* e, uint32 virtual_address, uint32 size) in
//		"memory_manager.c", then switch back to the user mode here
//	the freeMem function is empty, make sure to implement it.

void free(void* virtual_address)
{
	//TODO: [PROJECT 2025 - MS2 - [2] User Heap] free() [User Side]
	// Write your code here, remove the panic and write your code
	//panic("free() is not implemented yet...!!");

	 uint32 va = (uint32)virtual_address;
	    if (va < USER_HEAP_START || va >= USER_HEAP_MAX)
	        return;

	    uint32 page_index = (ROUNDDOWN(va,PAGE_SIZE) - USER_HEAP_START) / PAGE_SIZE;
	    uint32 allocated_pages;

	    if(page_index < 20000)
	            allocated_pages = va_frames_used1[page_index];
	        else if(page_index < 40000)
	            allocated_pages = va_frames_used2[page_index - 20000];
	        else if(page_index < 60000)
	            allocated_pages = va_frames_used3[page_index - 40000];
	        else if(page_index < 80000)
	            allocated_pages = va_frames_used4[page_index - 60000];
	        else if(page_index < 100000)
	            allocated_pages = va_frames_used5[page_index - 80000];
	        else if(page_index < 120000)
	            allocated_pages = va_frames_used6[page_index - 100000];
	        else
	            allocated_pages = va_frames_used7[page_index - 120000];

	    if (allocated_pages == 0)
	        return;

	    for(uint32 i = 0; i < allocated_pages; i++) {
	            uint32 curr_index = page_index + i;
	            if(curr_index < 20000) {
	                free_kheap_frames1[curr_index] = 0;
	            } else if(curr_index < 40000) {
	                free_kheap_frames2[curr_index - 20000] = 0;
	            } else if(curr_index < 60000) {
	                free_kheap_frames3[curr_index - 40000] = 0;
	            } else if(curr_index < 80000) {
	                free_kheap_frames4[curr_index - 60000] = 0;
	            } else if(curr_index < 100000) {
	                free_kheap_frames5[curr_index - 80000] = 0;
	            } else if(curr_index < 120000) {
	                free_kheap_frames6[curr_index - 100000] = 0;
	            } else {
	                free_kheap_frames7[curr_index - 120000] = 0;
	            }
	        }

	        if(page_index < 20000)
	            va_frames_used1[page_index] = 0;
	        else if(page_index < 40000)
	            va_frames_used2[page_index - 20000] = 0;
	        else if(page_index < 60000)
	            va_frames_used3[page_index - 40000] = 0;
	        else if(page_index < 80000)
	            va_frames_used4[page_index - 60000] = 0;
	        else if(page_index < 100000)
	            va_frames_used5[page_index - 80000] = 0;
	        else if(page_index < 120000)
	            va_frames_used6[page_index - 100000] = 0;
	        else
	            va_frames_used7[page_index - 120000] = 0;

	    sys_freeMem(va,allocated_pages*PAGE_SIZE);
	//you should get the size of the given allocation using its address
	//you need to call sys_freeMem()
	//refer to the project presentation and documentation for details
}

//==================================================================================//
//============================== BONUS FUNCTIONS ===================================//
//==================================================================================//

//=============
// [1] sfree():
//=============
//	This function frees the shared variable at the given virtual_address
//	To do this, we need to switch to the kernel, free the pages AND "EMPTY" PAGE TABLES
//	from main memory then switch back to the user again.
//
//	use sys_freeSharedObject(...); which switches to the kernel mode,
//	calls freeSharedObject(...) in "shared_memory_manager.c", then switch back to the user mode here
//	the freeSharedObject() function is empty, make sure to implement it.

void sfree(void* virtual_address)
{
	// Write your code here, remove the panic and write your code
	panic("sfree() is not required ...!!");

	//	1) you should find the ID of the shared variable at the given address
	//	2) you need to call sys_freeSharedObject()

}


//===============
// [2] realloc():
//===============

//	Attempts to resize the allocated space at "virtual_address" to "new_size" bytes,
//	possibly moving it in the heap.
//	If successful, returns the new virtual_address, in which case the old virtual_address must no longer be accessed.
//	On failure, returns a null pointer, and the old virtual_address remains valid.

//	A call with virtual_address = null is equivalent to malloc().
//	A call with new_size = zero is equivalent to free().

//  Hint: you may need to use the sys_moveMem(uint32 src_virtual_address, uint32 dst_virtual_address, uint32 size)
//		which switches to the kernel mode, calls moveMem(struct Env* e, uint32 src_virtual_address, uint32 dst_virtual_address, uint32 size)
//		in "memory_manager.c", then switch back to the user mode here
//	the moveMem function is empty, make sure to implement it.

void *realloc(void *virtual_address, uint32 new_size)
{
	// Write your code here, remove the panic and write your code
	panic("realloc() is not required yet...!!");

}
