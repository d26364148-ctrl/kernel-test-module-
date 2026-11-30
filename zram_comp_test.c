#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/shrinker.h>

static unsigned long shrinker_test_count(struct shrinker *shrinker,
					struct shrink_control *sc)
{
	return 0;
}

static unsigned long shrinker_test_scan(struct shrinker *shrinker,
				       struct shrink_control *sc)
{
	return SHRINK_STOP;
}

static struct shrinker shrinker_test_ops = {
	.count_objects = shrinker_test_count,
	.scan_objects  = shrinker_test_scan,
	.seeks         = DEFAULT_SEEKS,
};

static int __init shrinker_test_init(void)
{
	int ret = register_shrinker(&shrinker_test_ops);

	if (ret) {
		pr_err("shrinker_test: register_shrinker falhou (%d)\n", ret);
		return ret;
	}

	pr_info("shrinker_test: shrinker registrado\n");
	return 0;
}

static void __exit shrinker_test_exit(void)
{
	unregister_shrinker(&shrinker_test_ops);
	pr_info("shrinker_test: shrinker removido\n");
}

module_init(shrinker_test_init);
module_exit(shrinker_test_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("djfjfjfjjf");
MODULE_DESCRIPTION("Modulo kernel minimo com register_shrinker");
