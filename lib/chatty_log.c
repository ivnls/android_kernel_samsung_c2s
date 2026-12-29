// SPDX-License-Identifier: GPL-2.0
#include <linux/chatty_log.h>
#include <linux/device.h>
#include <linux/export.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>

static bool enable __read_mostly;
module_param(enable, bool, 0644);
MODULE_PARM_DESC(enable, "Print repetitive driver messages");

void __pr_chatty(const char *fmt, ...)
{
	struct va_format vaf;
	va_list args;

	if (!READ_ONCE(enable))
		return;

	va_start(args, fmt);
	vaf.fmt = fmt;
	vaf.va = &args;
	printk(KERN_INFO "%pV", &vaf);
	va_end(args);
}
EXPORT_SYMBOL(__pr_chatty);

void dev_chatty(const struct device *dev, const char *fmt, ...)
{
	struct va_format vaf;
	va_list args;

	if (!READ_ONCE(enable))
		return;

	va_start(args, fmt);
	vaf.fmt = fmt;
	vaf.va = &args;
	dev_info(dev, "%pV", &vaf);
	va_end(args);
}
EXPORT_SYMBOL(dev_chatty);
