#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/vmpressure.h>

static int vmpressure_mod_cb(struct notifier_block *nb, unsigned long pressure, void *data)
{
	pr_info("vmpressure_mod: pressure=%lu data=%p\n", pressure, data);
	return NOTIFY_DONE;
}

static struct notifier_block vmpressure_mod_nb = {
	.notifier_call = vmpressure_mod_cb,
};

static int __init vmpressure_mod_init(void)
{
	int ret;

	ret = vmpressure_notifier_register(&vmpressure_mod_nb);
	if (ret) {
		pr_err("vmpressure_mod: register failed (%d)\n", ret);
		return ret;
	}

	pr_info("vmpressure_mod: registered\n");
	return 0;
}

static void __exit vmpressure_mod_exit(void)
{
	vmpressure_notifier_unregister(&vmpressure_mod_nb);
	pr_info("vmpressure_mod: unregistered\n");
}

module_init(vmpressure_mod_init);
module_exit(vmpressure_mod_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("djfjfjfjjf");
MODULE_DESCRIPTION("Moto G30 vmpressure_notifier_register Module");
