
[torabo-tsuki LP](https://github.com/sekigon-gonnoc/torabo-tsuki-lp)用のZMKファームウェア

* _centralがついているuf2をトラックボールがついている方に、_peripheralを反対側に書き込んでください
* キーマップはkeymap-editorおよびzmk-studioで編集できます
* zmk-studioで保存した変更は、`config/keymap.keymap`より優先されます。レイヤーを増減したファームウェアを書き込んだ後は、zmk-studioで初期設定に戻してください

## Mac用キーマップ

MacをつなぐBLEプロファイルの番号は、`config/keymap.keymap`の`ble-profiles`で指定します。指定した番号のプロファイルを選んでいる間は、Mac用のレイヤーが自動で有効になります。USBで接続している時も、選んでいるプロファイルで決まります。
