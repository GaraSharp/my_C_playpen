/* 
 * title : chisq_cdf.c - Χ² CDF の計算例 - 適合度の検定に使うヨ
 * begin : 2026-09-28 17:17:22 
 * note  : GSL の使い方練習中
 * make  : cc -o chisq_cdf chisq_cdf.c -lgsl
 * usage : ./chisq_cdf [chisq=1] [dof=3]
 *       : 第一引数で Χ²値を指定
 *       : 第二引数で 自由度を指定
 * 
 */

#include <gsl/gsl_cdf.h>
#include <gsl/gsl_rng.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
   int  dof = 3;
   double  chi_val = 1.0;
   
   //  chi sq value
   if (argc > 1) {
     chi_val = atof(argv[1]);
   }
   //  freedom
   if (argc > 2) {
     dof = atoi(argv[2]);
   }

        //  計算結果表示
    printf("*** chisq cdf ***\n");
    printf("freedom     ; %d\n", dof);
    printf("chi sq      ; %g\n", chi_val);
    printf("chisq cdf   ; %g\n", gsl_cdf_chisq_Q(chi_val, dof));
    printf("(inv chisq cdf (0.05)) = %g\n", gsl_cdf_chisq_Qinv(0.05, dof));

    return 0;

}

