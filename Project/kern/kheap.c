#include <inc/memlayout.h>
#include <kern/kheap.h>
#include <kern/memory_manager.h>

//NOTE: All kernel heap allocations are multiples of PAGE_SIZE (4KB)

int free_kheap_frames1[20000] = {};
int free_kheap_frames2[20959] = {};
int va_frames_used1[20000] = {};
int va_frames_used2[20959] = {};
uint32 va_of_frames1[20000] = {};
uint32 va_of_frames2[20959] = {};
void* kmalloc(unsigned int size)
{
	//TODO: [PROJECT 2025 - MS1 - [1] Kernel Heap] kmalloc()
	// Write your code here, remove the panic and write your code
	//kpanic_into_prompt("kmalloc() is not implemented yet...!!");
	uint32 Size = ROUNDUP(size,PAGE_SIZE);
	uint32 Num_Frames = Size/PAGE_SIZE;
	int free = 0;
	int i =0;
	//cprintf("Num_Frames:%d\n",Num_Frames);
	for(;i<40959-Num_Frames;i++)
	{
		//cprintf("i:%d\n",i);
		free = 0;
		for(int j=0;j<Num_Frames;j++)
		{
			if(i+j <20000)
			{
			if(free_kheap_frames1[i+j]==0)
				free++;
			else
				break;
			}
			else
			{
				if(free_kheap_frames2[i+j-20000]==0)
					free++;
				else
					break;
							}

		}

		if(free==Num_Frames)
			break;
	}
	//cprintf("Free:%d\n",free);

	if(free!=Num_Frames)
		return NULL;
	for(int j=0;j<Num_Frames;j++)
	{
		//cprintf("j:%d\n",j);
		if(i+j<20000)
			free_kheap_frames1[i+j] = 1;
		else
			free_kheap_frames2[i+j-20000] = 1;
		uint32 map_va = KERNEL_HEAP_START + (i+j) * PAGE_SIZE;
		KERNEL_HEAP_MAX;
		struct Frame_Info* ptr_frame_info;
		int ret = allocate_frame(&ptr_frame_info) ;
		map_frame(ptr_page_directory, ptr_frame_info, (void*)map_va, PERM_WRITEABLE|PERM_PRESENT);
		uint32 frame_physical_address = kheap_physical_address(map_va);
		uint32 frame_number = frame_physical_address/PAGE_SIZE;
		if(frame_number<20000)
			va_of_frames1[frame_number] = map_va;
		else
			va_of_frames2[frame_number-20000]=map_va;
	}
	if(i<20000)
		va_frames_used1[i] = Num_Frames;
	else
		va_frames_used2[i-20000] = Num_Frames;
	return (void*)(KERNEL_HEAP_START + (i) * PAGE_SIZE);

	//NOTE: Allocation is based on FIRST FIT strategy
	//NOTE: All kernel heap allocations are multiples of PAGE_SIZE (4KB)
	//refer to the project presentation and documentation for details

	//change this "return" according to your answer
}

void kfree(void* virtual_address)
{
	//TODO: [PROJECT 2025 - MS1 - [1] Kernel Heap] kfree()
	// Write your code here, remove the panic and write your code
	//panic("kfree() is not implemented yet...!!");

	uint32 kheap_address = (uint32)virtual_address - KERNEL_HEAP_START;
	uint32 kheap_frame = kheap_address/PAGE_SIZE;
	int Num_Frames;
	if(kheap_frame<20000)
		Num_Frames = va_frames_used1[kheap_frame];
	else
		Num_Frames = va_frames_used2[kheap_frame-20000];
	for(int i=0;i<Num_Frames;i++)
	{
		uint32 physical_address = kheap_physical_address((uint32)virtual_address + i * PAGE_SIZE);
		uint32 frame_physical_address = ROUNDDOWN(physical_address,PAGE_SIZE);
		uint32 frame_number = frame_physical_address/PAGE_SIZE;
		if(kheap_frame+i < 20000)
			free_kheap_frames1[kheap_frame+i]=0;
		else
			free_kheap_frames2[kheap_frame+i-20000]=0;
		unmap_frame(ptr_page_directory, (void*)((uint32)virtual_address + i * PAGE_SIZE));

		if(frame_number<20000)
			va_of_frames1[frame_number] = 0;
		else
			va_of_frames2[frame_number-20000]=0;
	}

	if(kheap_frame<20000)
		va_frames_used1[kheap_frame] = 0;
	else
		va_frames_used2[kheap_frame-20000] = 0;
	//you need to get the size of the given allocation using its address
	//refer to the project presentation and documentation for details

}

unsigned int kheap_virtual_address(unsigned int physical_address)
{
	//	TODO: [PROJECT 2025 - MS1 - [1] Kernel Heap] kheap_virtual_address()
	//	 Write your code here, remove the panic and write your code
	// panic("kheap_virtual_address() is not implemented yet...!!");
	// too inefficient
	//	uint32 pa = ROUNDDOWN(physical_address,PAGE_SIZE);
	//	uint32 offset = physical_address&0x00000FFF;
	//	for(int i=0;i<40959;i++)
	//	{
	//		uint32 page_va = KERNEL_HEAP_START + i*PAGE_SIZE;
	//		uint32 page_pa = kheap_physical_address(page_va);
	//		if(page_pa==pa)
	//			return page_va + offset;
	//	}
	//	return 0;
//	uint32 pa = ROUNDDOWN(physical_address,PAGE_SIZE);
//	uint32 offset = physical_address&0x00000FFF;
//	for(int i=0;i<40959;i++)
//	{
//		if(va_of_frames[i]>0)
//		{
//		uint32 page_va = va_of_frames[i];
//		uint32 page_pa = kheap_physical_address(page_va);
//		if(page_pa==pa)
//			return page_va + offset;
//		}
//	}
//	return 0;

//	couldn't run it right
	uint32 frame_physical_address = ROUNDDOWN(physical_address,PAGE_SIZE);
	uint32 frame_number = frame_physical_address/PAGE_SIZE;
	uint32 offset = physical_address&0x00000FFF;
	uint32 page_virtual_address;
	if(frame_number<20000)
		page_virtual_address = va_of_frames1[frame_number];
	else
		page_virtual_address = va_of_frames2[frame_number-20000];

	uint32 kheap_virtual_address = page_virtual_address + offset;
	if(page_virtual_address==0)
		return 0;
	return kheap_virtual_address;


	//return the virtual address corresponding to given physical_address
	//refer to the project presentation and documentation for details

	//change this "return" according to your answer

}

unsigned int kheap_physical_address(unsigned int virtual_address)
{
	//TODO: [PROJECT 2025 - MS1 - [1] Kernel Heap] kheap_physical_address()
	// Write your code here, remove the panic and write your code
	//panic("kheap_physical_address() is not implemented yet...!!");

	uint32 offset = virtual_address&0x00000FFF;
	uint32 Page_table_offset =PTX(virtual_address);
	uint32* Page_table;
	get_page_table(ptr_page_directory,(void*)virtual_address,&Page_table);
	 if (Page_table == NULL)
		        return 0;
	 if ((Page_table[Page_table_offset] & PERM_PRESENT) == 0)
		 return 0;

	uint32 physical_address = (Page_table[Page_table_offset]&0xFFFFF000)|offset;
	return physical_address;

//	other implementation
//	if (virtual_address < KERNEL_HEAP_START || virtual_address >= KERNEL_HEAP_MAX)
//	        return 0;
//
//	    struct Frame_Info* frame_info = get_frame_info(ptr_page_directory, (void*)virtual_address, NULL);
//	    if (frame_info == NULL)
//	        return 0;
//
//	    uint32 offset = virtual_address % PAGE_SIZE;
//	    return to_physical_address(frame_info) + offset;


	//return the physical address corresponding to given virtual_address
	//refer to the project presentation and documentation for details

	//change this "return" according to your answer

	return 0;
}

void *krealloc(void *virtual_address, uint32 new_size)
{
	panic("krealloc() is not required...!!");
	return NULL;

}
