#include <linux/crypto.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>

#define ZRAM_COMP_ALG_NAME "zram_comp_test"

static int zram_comp_init(struct crypto_tfm *tfm)
{
	return 0;
}

static void zram_comp_exit(struct crypto_tfm *tfm)
{
}

static int zram_comp_compress(struct crypto_tfm *tfm,
			      const u8 *src, unsigned int slen,
			      u8 *dst, unsigned int *dlen)
{
	if (*dlen < slen)
		return -ENOSPC;

	memcpy(dst, src, slen);
	*dlen = slen;
	return 0;
}

static int zram_comp_decompress(struct crypto_tfm *tfm,
				const u8 *src, unsigned int slen,
				u8 *dst, unsigned int *dlen)
{
	if (*dlen < slen)
		return -ENOSPC;

	memcpy(dst, src, slen);
	*dlen = slen;
	return 0;
}

static struct crypto_alg zram_comp_alg = {
	.cra_name		= ZRAM_COMP_ALG_NAME,
	.cra_driver_name	= ZRAM_COMP_ALG_NAME "-generic",
	.cra_flags		= CRYPTO_ALG_TYPE_COMPRESS,
	.cra_ctxsize		= 0,
	.cra_module		= THIS_MODULE,
	.cra_init		= zram_comp_init,
	.cra_exit		= zram_comp_exit,
	.cra_u			= {
		.compress = {
			.coa_compress	= zram_comp_compress,
			.coa_decompress	= zram_comp_decompress,
		},
	},
};

static int __init zram_comp_mod_init(void)
{
	int ret = crypto_register_alg(&zram_comp_alg);

	if (ret) {
		pr_err("zram_comp_test: falha ao registrar comp (%d)\n", ret);
		return ret;
	}

	pr_info("zram_comp_test: registrado como compression (comp)\n");
	return 0;
}

static void __exit zram_comp_mod_exit(void)
{
	crypto_unregister_alg(&zram_comp_alg);
	pr_info("zram_comp_test: comp removido\n");
}

module_init(zram_comp_mod_init);
module_exit(zram_comp_mod_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("djfjfjfjjf");
MODULE_DESCRIPTION("Algoritmo de teste comp para conectar ao zcomp do zram");
