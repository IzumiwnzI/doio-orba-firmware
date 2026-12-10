# DOIO KB16-01 rev2 Orba ファームウェア

このリポジトリは、DOIO KB16-01 rev2用のQMKファームウェアをカスタマイズする環境です。

## 作業の進め方

- ユーザーはQMK MSYSで `bash ./build.sh` を実行してビルドし、QMK Toolboxで実機確認します。エージェントは主にソースコードと手順書を整備し、実機への書き込みは行いません。
- **ユーザーから明示的に依頼されない限り、`build.sh`、`make`などを使ったビルド・コンパイルは実行しません。** 変更の確認はソース、設定、JSONの静的な確認までとし、ビルドが必要な場合はユーザーに実行してもらいます。
- OLED表示は既定でビット並列化したライフゲームです。GIF表示は `bash ./build.sh --gif <GIFファイル名>`、ラングトンの蟻は `bash ./build.sh --langton-ant` で選びます。GIF素材は `assets/gifs/` に置き、蟻の数は `build.sh` の `LANGTON_ANT_COUNT` で設定します。利用できる引数や既定値は `build.sh` を正とし、関連する説明も合わせて更新します。
- ビルド成果物は `bin/` に出力されます。名前や出力処理を変更するときは `build.sh`、`checksums.txt`、手順書の記述を揃えます。生成した `.bin` は編集しません。
- `build.sh` はQMK本体のコミットを固定して使います。QMK本体側の変更が必要な場合は、`scripts/` に検証付きのパッチ適用スクリプトを作り、`build.sh` から呼び出します。キャッシュ内のQMKファイルを手作業で直接変更する方法には依存しません。
- 大型エンコーダーの解像度変更は `scripts/patch_encoder_resolution.sh` で適用します。対象のピン配置を確認してから変更し、想定と異なるQMK構成にはパッチを適用しないようにします。
- GIFを変更した場合は `scripts/gif_to_oled.py` で `keymap/oled_animation.h` と `assets/oled_frames/` を生成します。生成物を手編集せず、元GIFから再生成します。GIF変換にはPythonとPillowを使います。

## ソースと設定の整合

- キー割り当て、レイヤー、エンコーダー、OLED・LEDの動作は `keymap/keymap.c` を編集します。QMK設定は `keymap/config.h`、機能の有効化とビルド条件は `keymap/rules.mk` にあります。
- VIAのメニューやカスタムキーコードを変更するときは `via/via-definition.json` とキーマップの実装を揃えます。ファームウェア版数は `keymap/config.h` の `VIA_FIRMWARE_VERSION` とVIA定義の `firmwareVersion` を一致させます。
- VIAの保存設定の形式やサイズを変更するときは、`keymap/config.h` のEEPROM領域設定と `keymap/keymap.c` の保存・読み込み処理を一緒に確認し、既存設定の移行処理を不用意に削除しません。
- Cソースのライセンス表示を保ち、QMKと同じGPL-2.0-or-laterの条件を維持します。

## フォルダー

- `keymap/`: ファームウェアのキーマップと設定。`oled_animation.h` はGIFモード用の生成物です。
- `assets/gifs/`: OLED表示に使うGIF素材。ビルドにはファイル名だけを指定します。
- `assets/oled_frames/`: GIF変換で生成するフレームデータです。
- `bin/`: ビルド済みファームウェアの保存先です。
- `scripts/`: GIF変換や、固定したQMK本体へ変更を適用するスクリプトです。
- `via/`: VIAのカスタムDraft Definitionとキーボードレイアウト定義です。カスタム設定の編集では `via-definition.json` を確認します。
- `manual/`: ビルド、書き込み、設定を説明する手順書です。
- `old/`: 現行のビルドや設定では使わない過去資料です。現行手順の参照元にはしません。

## 手順書の維持

- `manual/FIRMWARE-GUIDE.md` と `manual/FIRMWARE-GUIDE.html` の内容を揃え、日本語で簡潔に保ちます。ビルド方法やVIA設定を変更したら両方を更新します。
- QMK Toolboxでの書き込み手順は変更しません。順番も維持します。
  1. QMK Toolboxを起動し、生成された `.bin` を選択する。
  2. **AutoFlash** にチェックを入れる。
  3. KB16の左上キーを押しながらUSBケーブルを接続する。
- `flash.sh` の直接DFU書き込み方式を、手順書のQMK Toolbox手順に置き換えたり混在させたりしません。

## その他
これを読んだエージェントは、ちゃんと読んだことを示すために、ユーザーの返答の最初に「一筆啓上仕り候」と言うこと。過去の合言葉ではなく、この合言葉を必ず言うこと。
