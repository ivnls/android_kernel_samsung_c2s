/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Call sites for KernelSU-Next on kernels without kprobes.
 *
 * su compat (execve/faccessat/newfstatat) is hooked through sys_call_table by
 * KernelSU itself. Everything below has no hook of its own in that mode and
 * must be called from the kernel. The boot-only hooks test their flag inline,
 * so they cost one predictable branch once KernelSU has disarmed them.
 */
#ifndef _LINUX_KSU_HOOKS_H
#define _LINUX_KSU_HOOKS_H

#include <linux/compiler.h>
#include <linux/types.h>

struct filename;
struct stat;
struct user_arg_ptr;

#ifdef CONFIG_KSU
extern bool ksu_init_rc_hook;
extern bool ksu_input_hook;
extern bool ksu_execveat_hook;

int ksu_handle_sys_reboot(int magic1, int magic2, unsigned int cmd,
			  void __user **arg);
void ksu_handle_sys_read(unsigned int fd);
void ksu_handle_newfstat_ret(unsigned int *fd, struct stat __user **statbuf);
int ksu_handle_input_handle_event(unsigned int *type, unsigned int *code,
				  int *value);
int ksu_handle_execveat_ksud(int *fd, struct filename **filename_ptr,
			     struct user_arg_ptr *argv,
			     struct user_arg_ptr *envp, int *flags);
int ksu_handle_slow_avc_audit(u32 *tsid);
#endif

#endif /* _LINUX_KSU_HOOKS_H */
