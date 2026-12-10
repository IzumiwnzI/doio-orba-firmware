# DOIO KB16-01 rev2 Orba Firmware

QMKカスタムファームウェアの設定・ビルド・書き込み・VIA操作をまとめた手順書です。

## 手順書

[FIRMWARE-GUIDE.md](FIRMWARE-GUIDE.md) に、GIF／ライフゲームの切り替え、OLED・LEDの設定、VIAの使い方、ホスト連携をまとめています。ブラウザーで読む場合は [HTML版](FIRMWARE-GUIDE.html) を開いてください。

## 主な機能

- GIFアニメーションまたは118×32のトーラス型ライフゲーム（生存率連動補給、右端10pxは空白）をOLEDに表示
- VIA経由のOLED明るさ、無操作時のキーLED消灯、個別LED上書き、Color Code選択式のレイヤー表示、8色のカラーコード、4本のシーケンス
- 3つのエンコーダーとRGB Matrix
- raw-HIDおよびUSB-MIDI SysExによるホスト制御

VIA用キーボード定義は [via-definition.json](via-definition.json) です。GIF変換スクリプトは [scripts/gif_to_oled.py](scripts/gif_to_oled.py)、ビルドは `build.sh` を使います。書き込みは [FIRMWARE-GUIDE.md](FIRMWARE-GUIDE.md) のQMK Toolbox手順に従ってください。
