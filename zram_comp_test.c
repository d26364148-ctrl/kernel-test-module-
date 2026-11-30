#include <linux/crypto.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/string.h>

#define ZRAM_COMP_ALG_NAME "zram_comp_test"

struct zram_comp_test_ctx {
	u8 dummy;
};

static int zram_comp_test_init(struct crypto_tfm *tfm)
{
	struct zram_comp_test_ctx *ctx = crypto_tfm_ctx(tfm);

	ctx->dummy = 0;
	pr_info("zram_comp_test: tfm init\n");
	return 0;
}

static int zram_comp_test_compress(struct crypto_tfm *tfm,
				   const u8 *src, unsigned int slen,
				   u8 *dst, unsigned int *dlen)
{
	if (*dlen < slen)
		return -ENOSPC;

	memcpy(dst, src, slen);
	*dlen = slen;
	return 0;
}

static int zram_comp_test_decompress(struct crypto_tfm *tfm,
				     const u8 *src, unsigned int slen,
				     u8 *dst, unsigned int *dlen)
{
	if (*dlen < slen)
		return -ENOSPC;

	memcpy(dst, src, slen);
	*dlen = slen;
	return 0;
}

static struct crypto_alg zram_comp_test_alg = {
	.cra_name		= ZRAM_COMP_ALG_NAME,
	.cra_driver_name	= ZRAM_COMP_ALG_NAME "-generic",
	.cra_flags		= CRYPTO_ALG_TYPE_COMPRESS,
	.cra_ctxsize		= sizeof(struct zram_comp_test_ctx),
	.cra_module		= THIS_MODULE,
	.cra_init		= zram_comp_test_init,
	.cra_u			= {
		.compress = {
			.coa_compress	= zram_comp_test_compress,
			.coa_decompress	= zram_comp_test_decompress,
		},
	},
};

static int __init zram_comp_test_mod_init(void)
{
	int ret = crypto_register_alg(&zram_comp_test_alg);

	if (ret) {
		pr_err("zram_comp_test: falha ao registrar (%d)\n", ret);
		return ret;
	}

	pr_info("zram_comp_test: registrado na Crypto API\n");
	return 0;
}

static void __exit zram_comp_test_mod_exit(void)
{
	crypto_unregister_alg(&zram_comp_test_alg);
	pr_info("zram_comp_test: removido da Crypto API\n");
}

module_init(zram_comp_test_mod_init);
module_exit(zram_comp_test_mod_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("djfjfjfjjf");
MODULE_DESCRIPTION("Modulo de teste de algoritmo de compressao para zram via Crypto API");
