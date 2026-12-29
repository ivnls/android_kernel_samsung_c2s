/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Informational messages that a driver emits on every power cycle or poll.
 *
 * They are dropped unless /sys/module/chatty_log/parameters/enable (or
 * chatty_log.enable=1 on the command line) is set.
 *
 * These are functions, not macros around "if (enable)", on purpose: several
 * callers read device registers in their arguments, and that read also flushes
 * the preceding posted writes. The arguments must be evaluated either way.
 */
#ifndef _LINUX_CHATTY_LOG_H
#define _LINUX_CHATTY_LOG_H

#include <linux/compiler.h>
#include <linux/printk.h>

struct device;

__printf(1, 2) void __pr_chatty(const char *fmt, ...);
__printf(2, 3) void dev_chatty(const struct device *dev, const char *fmt, ...);

#define pr_chatty(fmt, ...) __pr_chatty(pr_fmt(fmt), ##__VA_ARGS__)

#endif
