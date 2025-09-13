/* pagedir.c - Page directory management for PintOS */

#include "userprog/pagedir.h"
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "threads/init.h"
#include "threads/pte.h"
#include "threads/palloc.h"

/* Creates a new page directory that has mappings for kernel
   virtual addresses, but none for user virtual addresses.
   Returns the new page directory, or a null pointer if memory
   allocation fails. */
uint64_t *
pml4_create(void)
{
	uint64_t *pml4 = palloc_get_page(0);
	if (pml4 != NULL)
		memcpy(pml4, base_pml4, PGSIZE);
	return pml4;
}

/* Destroys page directory PD, freeing all the pages it
   references. */
void
pml4_destroy(uint64_t *pml4)
{
	if (pml4 == NULL)
		return;

	ASSERT(pml4 != base_pml4);

	/* Clear all entries in the page directory. */
	for (int i = 0; i < PGSIZE / sizeof *pml4; i++)
		if (pml4[i] & PTE_P)
			palloc_free_page(PTE_ADDR(pml4[i]));
	palloc_free_page(pml4);
}

/* Returns the address of the page table entry for virtual
   address VADDR in page directory PD.
   If PD does not contain a page table for VADDR, behavior depends
   on CREATE.  If CREATE is true, then a new page table is
   created and a pointer into it is returned.  Otherwise, a null
   pointer is returned. */
static uint64_t *
lookup_page(uint64_t *pml4, const void *vaddr, bool create)
{
	uint64_t *pte;

	ASSERT(pml4 != NULL);

	/* Check for a page table for VADDR.
	   If one is missing, create it if requested. */
	pte = pml4e_walk(pml4, (uint64_t)vaddr, create);
	if (pte != NULL && (*pte & PTE_P) != 0)
		return pte;
	else
		return create ? pte : NULL;
}

/* Adds a mapping in page directory PD from user virtual page
   UPAGE to the physical frame identified by kernel virtual
   address KPAGE.  UPAGE must not already be mapped.  KPAGE
   should probably be a page obtained from the user pool
   with palloc_get_page().
   If WRITABLE is true, the user process may modify the page;
   otherwise, it is read-only.
   UPAGE must be aligned to a page boundary. */
bool
pml4_set_page(uint64_t *pml4, void *upage, void *kpage, bool writable)
{
	uint64_t *pte;

	ASSERT(pg_ofs(upage) == 0);
	ASSERT(pg_ofs(kpage) == 0);
	ASSERT(is_user_vaddr(upage));
	ASSERT(vtop(kpage) >> PTSHIFT < init_ram_pages);
	ASSERT(pml4 != base_pml4);

	pte = lookup_page(pml4, upage, true);

	if (pte != NULL)
	{
		ASSERT((*pte & PTE_P) == 0);
		*pte = pte_create(kpage, writable);
		return true;
	}
	return false;
}

/* Looks up the physical address that corresponds to user virtual
   address UADDR in PD.  Returns the kernel virtual address
   corresponding to that physical address, or a null pointer if
   UADDR is not mapped. */
void *
pml4_get_page(uint64_t *pml4, const void *uaddr)
{
	uint64_t *pte;

	ASSERT(is_user_vaddr(uaddr));

	pte = lookup_page(pml4, uaddr, false);
	if (pte != NULL && (*pte & PTE_P) != 0)
		return pte_get_page(*pte) + pg_ofs(uaddr);
	else
		return NULL;
}

/* Marks user virtual page UPAGE "not present" in page directory
   PD.  Later accesses to the page will fault.  Other bits in
   the page table entry are preserved.
   UPAGE need not be mapped. */
void
pml4_clear_page(uint64_t *pml4, void *upage)
{
	uint64_t *pte;
	ASSERT(pg_ofs(upage) == 0);
	ASSERT(is_user_vaddr(upage));

	pte = lookup_page(pml4, upage, false);
	if (pte != NULL && (*pte & PTE_P) != 0)
	{
		*pte &= ~PTE_P;
		if (rcr3() == vtop(pml4))
			invlpg((uint64_t)upage);
	}
}

/* Returns true if the PTE for user virtual page UPAGE is
   dirty, that is, if the page has been modified since the PTE
   was installed.
   UPAGE need not be mapped. */
bool
pml4_is_dirty(uint64_t *pml4, const void *upage)
{
	uint64_t *pte;
	ASSERT(pg_ofs(upage) == 0);
	ASSERT(is_user_vaddr(upage));

	pte = lookup_page(pml4, upage, false);
	return pte != NULL && (*pte & PTE_D) != 0;
}

/* Set the dirty bit to DIRTY in the PTE for user virtual page
   UPAGE. */
void
pml4_set_dirty(uint64_t *pml4, const void *upage, bool dirty)
{
	uint64_t *pte;
	ASSERT(pg_ofs(upage) == 0);
	ASSERT(is_user_vaddr(upage));

	pte = lookup_page(pml4, upage, false);
	if (pte != NULL)
	{
		if (dirty)
			*pte |= PTE_D;
		else
		{
			*pte &= ~(uint32_t)PTE_D;
			*pte |= PTE_A;
		}
		if (rcr3() == vtop(pml4))
			invlpg((uint64_t)upage);
	}
}

/* Returns true if the PTE for user virtual page UPAGE has been
   accessed recently, that is, between the time the PTE was
   installed and the last time it was cleared.  See the
   `Accessed' bit in the PTE, which is available only on some
   processors.
   UPAGE need not be mapped. */
bool
pml4_is_accessed(uint64_t *pml4, const void *upage)
{
	uint64_t *pte;
	ASSERT(pg_ofs(upage) == 0);
	ASSERT(is_user_vaddr(upage));

	pte = lookup_page(pml4, upage, false);
	return pte != NULL && (*pte & PTE_A) != 0;
}

/* Sets the accessed bit to ACCESSED in the PTE for user virtual
   page UPAGE. */
void
pml4_set_accessed(uint64_t *pml4, const void *upage, bool accessed)
{
	uint64_t *pte;
	ASSERT(pg_ofs(upage) == 0);
	ASSERT(is_user_vaddr(upage));

	pte = lookup_page(pml4, upage, false);
	if (pte != NULL)
	{
		if (accessed)
			*pte |= PTE_A;
		else
			*pte &= ~(uint32_t)PTE_A;
		if (rcr3() == vtop(pml4))
			invlpg((uint64_t)upage);
	}
}

/* We're using 64-bit x86-64 page tables, so we need to
   allocate page directories from the user pool. */
static void *
pml4_alloc_page(void)
{
	return palloc_get_page(PAL_USER | PAL_ZERO);
}

/* Creates a new page table.  Returns the new page table, or a
   null pointer if memory allocation fails. */
static uint64_t *
pml4_create_page_table(void)
{
	uint64_t *pt = pml4_alloc_page();
	if (pt != NULL)
		memset(pt, 0, PGSIZE);
	return pt;
}

/* Creates a new page directory entry.  Returns the new page
   directory entry, or a null pointer if memory allocation
   fails. */
static uint64_t *
pml4_create_pdpt(void)
{
	uint64_t *pdpt = pml4_alloc_page();
	if (pdpt != NULL)
		memset(pdpt, 0, PGSIZE);
	return pdpt;
}

/* Creates a new page directory.  Returns the new page
   directory, or a null pointer if memory allocation fails. */
static uint64_t *
pml4_create_pd(void)
{
	uint64_t *pd = pml4_alloc_page();
	if (pd != NULL)
		memset(pd, 0, PGSIZE);
	return pd;
}

/* Creates a new page table entry.  Returns the new page
   table entry, or a null pointer if memory allocation fails. */
static uint64_t *
pml4_create_pt(void)
{
	uint64_t *pt = pml4_alloc_page();
	if (pt != NULL)
		memset(pt, 0, PGSIZE);
	return pt;
}

/* Walks the page table to find the page table entry for
   virtual address VADDR.  Returns the page table entry's
   address, or a null pointer if the page table entry doesn't
   exist.
   If CREATE is true, then any missing page tables are created
   as needed. */
uint64_t *
pml4e_walk(uint64_t *pml4, const uint64_t va, bool create)
{
	const int pml4_shift = 39;
	const int pdpt_shift = 30;
	const int pd_shift = 21;
	const int pt_shift = 12;
	const uint64_t pml4_mask = 0x1ff;
	const uint64_t pdpt_mask = 0x1ff;
	const uint64_t pd_mask = 0x1ff;
	const uint64_t pt_mask = 0x1ff;

	ASSERT(pml4 != NULL);
	ASSERT((va & PGMASK) == 0);

	int pml4_index = (va >> pml4_shift) & pml4_mask;
	uint64_t *pml4e = &pml4[pml4_index];

	if (!(*pml4e & PTE_P))
	{
		if (!create)
			return NULL;

		uint64_t *pdpt = pml4_create_pdpt();
		if (pdpt == NULL)
			return NULL;

		*pml4e = pte_create(pdpt, true);
	}

	uint64_t *pdpt = (uint64_t *)PTE_ADDR(*pml4e);
	int pdpt_index = (va >> pdpt_shift) & pdpt_mask;
	uint64_t *pdpte = &pdpt[pdpt_index];

	if (!(*pdpte & PTE_P))
	{
		if (!create)
			return NULL;

		uint64_t *pd = pml4_create_pd();
		if (pd == NULL)
			return NULL;

		*pdpte = pte_create(pd, true);
	}

	uint64_t *pd = (uint64_t *)PTE_ADDR(*pdpte);
	int pd_index = (va >> pd_shift) & pd_mask;
	uint64_t *pde = &pd[pd_index];

	if (!(*pde & PTE_P))
	{
		if (!create)
			return NULL;

		uint64_t *pt = pml4_create_pt();
		if (pt == NULL)
			return NULL;

		*pde = pte_create(pt, true);
	}

	uint64_t *pt = (uint64_t *)PTE_ADDR(*pde);
	int pt_index = (va >> pt_shift) & pt_mask;
	return &pt[pt_index];
}

/* Loads page directory PD into the CPU's page directory base
   register. */
void
pml4_activate(uint64_t *pml4)
{
	if (pml4 == NULL)
		pml4 = base_pml4;

	/* Activate secondary page table. */
	lcr3(vtop(pml4));

	/* Enable paging. */
	uint64_t cr0 = rcr0();
	cr0 |= CR0_PE | CR0_PG | CR0_WP | CR0_AM | CR0_NE | CR0_TS | CR0_EM | CR0_MP;
	cr0 &= ~(CR0_TS | CR0_EM);
	lcr0(cr0);
}

