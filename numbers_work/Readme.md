---
title : Readme.md
begin : 2026-10-08 19:42:51 

---

## Numbers mini 研究

Numbers mini の当選番号に偏りがあったりしないのか、検定してみたゾ。

### ファイル一覧

+ Readme.md           このファイル
+ seikei.awk          簡易インチキフォーマッタ
+ shuukei.awk         Numbers mini 集計スクリプト
+ numbers_list.txt    Numbers 記録  (原本)
+ numbers.tbl         Numbers 記録  (整形後)
+ chisq_cdf.c         Χ² 数表 計算プログラム

## 使い方

0. chisq_cdf.c  のコンパイル

GSL (Gnu Scientific Library ) を入れておいて、

```
$ cc -o chisq_cdf chisq_cdf.c -lgsl
```

でコンパイル。

1. Numbers の結果を追記

ファイル numbers_list.txt に、記録を追記していきます。

2. 整形する

つぎの様にして、ファイルを整形します。

```
$ awk -f seikei.awk numbers_list.txt > numbers.tbl
```

3. Numbers mini の Χ²検定 (適合度の検定) を行うには

整形後のファイル numbers.tbl から、Χ²値を計算します。

```
$ awk -f shuukei.awk numbers.tbl 
... (略) ... 
13 : 67	70.88
20 : 73	70.88
19 : 78	70.88
55 : 71	70.88
*** chi^2 = 73.0327
```

続いて、得られた Χ²値から、cdf を計算します。自由度は 100-1 = 99 とします。

```
$ ./chisq_cdf 73.0327 99
*** chisq cdf ***
freedom     ; 99
chi sq      ; 73.0327
chisq cdf   ; 0.976625
(inv chisq cdf (0.05)) = 123.225
```

chisq cdf の値が 0.05 以下となると、それが棄却域という具合。この例では、0.9766 と、十分起こりうる確率と考えられ、出現確率に疑問があるとは言えない、という判断になりました。

chisq cdf が 0.05 (以下) になる Χ²値は、123.225 と出ております。計算した Χ²値が これより大きい場合は「こうなる確率は 5%以下だろうから、チョット疑ってみるよ」という値。

4. numbers 3 で「出ていない」数字を調べる

7000回以上、発売されており、Numbers mini については 2桁の数字なので、全て出ております。
しかし、Numbers 3, 4 は、まだ、全ての数字が出ているのか、わかりません。

そこで、Numbers 3 について、簡単に調べてみました。以下のようにすると、見つけられそうです。

```
$ awk '{ print $3 }' numbers.tbl | sort | uniq | awk '{ printf "%03d - %03d\n", NR-1, $1 }' | less
```

で、対になっていない行を探すと、

```
893 - 893
894 - 895    ←  ココ
895 - 896
896 - 897
```

で、894 がまだ、出ていない数字であると判明しました。(2026-10-08 現在)

### revision historica

2026-10-08 first appearance on web

いじょ。
