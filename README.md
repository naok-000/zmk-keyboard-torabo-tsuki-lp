
[torabo-tsuki LP](https://github.com/sekigon-gonnoc/torabo-tsuki-lp)用のZMKファームウェア

* _centralがついているuf2をトラックボールがついている方に、_peripheralを反対側に書き込んでください
* キーマップはkeymap-editorおよびzmk-studioで編集できます
* zmk-studioで保存した変更は、`config/keymap.keymap`より優先されます。レイヤーを増減したファームウェアを書き込んだ後は、zmk-studioで初期設定に戻してください

## Mac用キーマップ

MacをつなぐBLEプロファイルの番号は、`config/keymap.keymap`の`ble-profiles`で指定します。指定した番号のプロファイルを選んでいる間は、Mac用のレイヤーが自動で有効になります。USBで接続している時も、選んでいるプロファイルで決まります。

## Nixでのローカルビルド

x86_64 LinuxとApple SiliconのMacで使えます。

初回だけ、westのワークスペースを作ります。約2GBの空き容量が必要です。

```sh
nix develop
WS=~/zmk-ws
mkdir -p $WS/config && cp config/west.yml $WS/config/
(cd $WS && west init -l config && west update --narrow -o=--depth=1)
```

- ワークスペースは、このリポジトリの外に作ってください。中に作ると、Zephyr本体の展開先が、このリポジトリの`zephyr/`と衝突します。
- Macでは、`/tmp`の下にも作らないでください。`/tmp`はシンボリックリンクで、パスの食い違いによりビルドが失敗します。

ビルドは、このリポジトリの直下で実行します。

```sh
nix develop
WS=~/zmk-ws REPO=$PWD
export Zephyr_DIR=$WS/zephyr/share/zephyr-package/cmake
(cd $WS && python3 -m west build -p -s zmk/app -d build/right_central -b bmp_boost \
  -S 'studio-rpc-usb-uart split-central input-trackball input-listener' \
  -- -DSHIELD=torabo_tsuki_lp_right -DZMK_CONFIG=$REPO/config -DZMK_EXTRA_MODULES=$REPO)
```

- `~/zmk-ws/build/right_central/zephyr/zmk.uf2`が作られます。
- `west build`では、nanopbの生成に失敗します。nixpkgsの`west`コマンドが使うPythonに、setuptoolsが含まれないためです。
- 他の構成をビルドする時は、`-S`と`-DSHIELD`を`build.yaml`の値に変え、`-d`に別の名前を指定します。
- `config/west.yml`を変えた時は、`$WS/config/`にコピーし直して`west update`を実行します。
