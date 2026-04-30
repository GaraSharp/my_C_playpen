---
title : Readme.md
begin : 2026-04-30 01:13:07 

---

## 1. Mandelbrot set graphics with Xaw

Mandelbrot set graphics を X Xaw にて表示するプログラムだよん。

### コンパイル

`libXaw7-dev` などの Xaw 開発のパッケージを導入しておき、

`cc -o mandel_zoom mandel_zoom.c -lXaw -lXt -lX11 -lm` 

とすると、バイナリができあがります。これを実行するだけ。

標準では、Mandelbrot set graphics の表示ですが、繰り返し計算部を少し変更するだけで Burning Ship fractal の表示にも対応します。
その場合、`-DBURNSHIP` という定数を付けてコンパイルします。

`cc -o mandel_zoom mandel_zoom.c -lXaw -lXt -lX11 -lm -DBURNSHIP`

### Usage and Dosage

プログラムを実行すると、ドギツイ色合いで Mandelbrot set graphics が表示されます。

1. 画像の中で、拡大したい所にマウスポインタを持っていき、クリック (マウスボタン #1) するとズームインします
2. 右クリック (マウスボタン #3) を押すと、プログラムが終了します 
3. シフトキーを押しながらマウスボタン #1 を押すと、マウスポインタの場所を中心にズームアウトします

### Insider note

- Burning ship fractal をやって初めて知ったのですが、虚数軸の表示方向が逆だったのですネ。上が負、下が正、という具合

- 8色で表示するという手法は、V `example/gg/mandelbrot.v` を参考にしました。8色でも、iteration count の剰余で割り当てるとうまく表示できるのですネ

- 作っているのは Ubuntu 上ですが、MacBook Air M1 でも動きましたヨ (要 XQuartz)。termuxでも動くはずですが、まだ試しておりません。

### revision historica

2026-04-30 first appearance

いじょ
