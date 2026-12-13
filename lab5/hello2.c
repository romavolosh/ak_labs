// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/moduleparam.h>

#include "hello1.h"

MODULE_AUTHOR("Roman Voloshyn, IO-44");
MODULE_DESCRIPTION("Hello counter that calls print_hello()");
MODULE_LICENSE("Dual BSD/GPL");

static unsigned int howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "How many times to print Hello, world! (default 1)");

static int __init hello2_init(void)
{
	unsigned int i;
	int ret;

	if (howmany > 10) {
		pr_err("hello2: howmany=%u is greater than 10\n", howmany);
		return -EINVAL;
	}
	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		pr_warn("hello2: howmany=%u is unusual, continuing\n", howmany);

	for (i = 0; i < howmany; i++) {
		ret = print_hello();
		if (ret)
			return ret;
	}
	return 0;
}

static void __exit hello2_exit(void)
{
}

module_init(hello2_init);
module_exit(hello2_exit);
