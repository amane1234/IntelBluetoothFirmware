//
//  zutil.c
//  itlwm
//
//  Created by qcwap on 2020/9/4.
//  Copyright © 2020 钟先耀. All rights reserved.
//

#include <zutil.h>
extern "C" {
    typedef struct z_mem
    {
        UInt64 alloc_size;
        UInt64 pad;          // keeps data 16-byte aligned for zlib's pointer-bearing structs
        UInt8 data[0];
    } z_mem;
    
    void *zcalloc(void *opaque, uint items, uint size)
    {
        void* result = NULL;
        z_mem* zmem = NULL;
        UInt64 allocSize64 = (UInt64)items * size + sizeof(z_mem);
        if (allocSize64 > 0x7fffffffULL)   // also catches items * size overflow
            return NULL;
        UInt32 allocSize = (UInt32)allocSize64;
        
        zmem = (z_mem*)IOMallocZero(allocSize);
        
        if (zmem)
        {
            zmem->alloc_size = allocSize;
            result = (void*)&(zmem->data);
        }
        
        return result;
    }
    
    void zcfree(void *opaque, void *ptr)
    {
        if (!ptr) {
            return;
        }
        z_mem* zmem = (z_mem*)((UInt8 *)ptr - offsetof(z_mem, data));
        IOFree((void*)zmem, (vm_size_t)zmem->alloc_size);
    }
}

int _stop(struct kmod_info*, void*) {
    IOLog("_stop(struct kmod_info*, void*) has been invoked\n");
    return 0;
};
int _start(struct kmod_info*, void*) {
    IOLog("_start(struct kmod_info*, void*) has been invoked\n");
    return 0;
};    
