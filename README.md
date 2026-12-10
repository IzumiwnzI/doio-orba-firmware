# DOIO KB16-01 rev2 Orba Firmware

DOIO KB16-01 rev2向けのQMKファームウェアです。

## 派生元とライセンス

本リポジトリは、[holofermes/orba-doio](https://github.com/holofermes/orba-doio) のファームウェアを基にした派生プロジェクトです。元プロジェクトの実装と著作権表示を尊重し、変更を加えて開発しています。Git履歴は独立しており、GitHub上のforkネットワークとは別のリポジトリです。

ライセンスは **GPL-2.0-or-later** です。再配布や改変の際は [LICENSE](./LICENSE) と各ソースファイルの著作権表示を確認してください。

## 主な機能・変更

- 元プロジェクトのVIA対応、3つのエンコーダー、キーごとのRGB、ホスト連携（VIA raw-HID／USB-MIDI SysEx）を継承。
- OLED表示を拡張。既定のビット並列化ライフゲームに加え、GIFアニメーションとラングトンの蟻を選択可能。
- VIAの設定メニューやキー割り当てを拡張し、OLED・LED・レイヤー・シーケンスを設定可能。
- 無操作時のOLED・RGB LED消灯、USBサスペンド時のLED消灯、LED輝度制限を追加。
- QMK本体のコミットを固定し、エンコーダー解像度とライフゲーム用ADC設定を検証付きスクリプトで適用。

## ビルド

QMK MSYSでリポジトリに移動して実行します。

```sh
bash ./build.sh
bash ./build.sh --gif my-animation.gif
bash ./build.sh --langton-ant
```

引数を省略するとライフゲームを表示します。GIF素材は `assets/gifs/` に置き、ファイル名を指定してください。詳細は[ファームウェア手順書](./manual/FIRMWARE-GUIDE.md)を参照してください。

## ディレクトリ

- `keymap/` — キーマップとQMK設定
- `scripts/` — GIF変換とQMKへの検証付きパッチ
- `assets/gifs/` — OLED用GIF素材
- `via/` — VIA定義とキーマップJSON
- `manual/` — ビルド・設定手順
