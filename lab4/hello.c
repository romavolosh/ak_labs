// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>

MODULE_AUTHOR("Roman Voloshyn, IO-44");
MODULE_DESCRIPTION("Hello, world: print counter and timestamps");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "How many times to print Hello, world! (default 1)");

struct hello_item {
	struct list_head list;
	ktime_t time;
};

static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	unsigned int i;

	if (howmany > 10) {
		pr_err("hello: howmany=%u is greater than 10\n", howmany);
		return -EINVAL;
	}
	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("hello: howmany=%u is unusual, continuing\n", howmany);

	for (i = 0; i < howmany; i++) {
		struct hello_item *item;

		item = kmalloc(sizeof(*item), GFP_KERNEL);
		if (!item)
			return -ENOMEM;
		item->time = ktime_get();
		list_add_tail(&item->list, &hello_list);
		pr_info("Hello, world!\n");
	}
	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_item *item, *tmp;

	list_for_each_entry_safe(item, tmp, &hello_list, list) {
		pr_info("hello: printed at %lld ns\n",
			(long long)ktime_to_ns(item->time));
		list_del(&item->list);
		kfree(item);
	}
}

module_init(hello_init);
module_exit(hello_exit);
