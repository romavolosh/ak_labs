// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/slab.h>

#include "hello1.h"

MODULE_AUTHOR("Roman Voloshyn, IO-44");
MODULE_DESCRIPTION("Hello list; the 5th allocation is forced to fail");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_item {
	struct list_head list;
	ktime_t before;
	ktime_t after;
};

static LIST_HEAD(hello_list);
static unsigned int prints;

int print_hello(void)
{
	struct hello_item *item;
	ktime_t before, after;

	prints++;
	item = kmalloc(sizeof(*item), GFP_KERNEL);
	if (prints == 5) {
		kfree(item);
		item = NULL;
	}
	BUG_ON(!item);

	before = ktime_get();
	pr_info("Hello, world!\n");
	after = ktime_get();

	item->before = before;
	item->after = after;
	list_add_tail(&item->list, &hello_list);
	return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
	return 0;
}

static void __exit hello1_exit(void)
{
	struct hello_item *item, *tmp;

	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		pr_info("hello1: print took %lld ns\n",
			(long long)ktime_to_ns(ktime_sub(item->after, item->before)));
		list_del(&item->list);
		kfree(item);
	}
}

module_init(hello1_init);
module_exit(hello1_exit);
