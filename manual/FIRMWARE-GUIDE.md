# Orba ファームウェア手順書

DOIO KB16-01 rev2のビルド、書き込み、OLED・LED・VIA設定をまとめています。HTML版は [FIRMWARE-GUIDE.html](FIRMWARE-GUIDE.html) です。

## ビルドと書き込み

QMK MSYSでこのリポジトリに移動し、表示したいOLEDモードに合わせて実行します。

```sh
bash ./build.sh --life-game
bash ./build.sh --gif my-animation.gif
bash ./build.sh --langton-ant
```

引数を省略した場合も `--life-game` を指定した場合も、ビット並列化したライフゲームを表示します。GIFは `assets/gifs/` に置き、ファイル名だけ指定してください。`--gif` の後に名前を省略すると、`build.sh` の `GIF_NAME` が使われます。ラングトンの蟻の数は `build.sh` 冒頭の `LANGTON_ANT_COUNT` で設定し、初期値は1匹です（1〜255匹）。実行後に `Hit enter :` と表示されたらEnterキーを押して続行します。生成先はリポジトリ直下で、ファイル名は `build.sh` 冒頭の `BIN_NAME` で設定します。

生成された `.bin` をQMK Toolboxで書き込みます。

1. QMK Toolboxを起動し、生成された `.bin` を選択します。
2. **AutoFlash** にチェックを入れます。
3. KB16の左上キーを押しながらUSBケーブルを接続します。

`build.sh` はユーザーキャッシュの `~/.cache/orba-qmk/qmk_firmware/` を使い、固定したQMKコミットに切り替えてビルドします。QMK本体やQMK CLIがまだない環境では、初回ビルド時にインターネット接続が必要です。GIFモードではPythonとPillowも使います。Pillowがない場合は、QMK MSYSで `python -m pip install pillow` を実行してください。

## 表示モードと初期設定

ライフゲームはOLEDの左118×32ピクセルに表示し、右端10ピクセルを空けます。盤面の端は上下左右でつながり、Conwayのライフゲームのルールで更新します。開始時は約22%のセルを生存状態にし、各世代の開始時に生存率が12%未満なら8セル、12%以上20%未満なら5セル、20%以上42%以下なら2セルを追加します。42%を超えると追加しません。

ライフゲームは盤面を行ごとにビットパックし、近傍セルの生死をビット演算で並列に数えます。描画も8×8タイル単位のビット転置でOLED形式へ変換します。

ラングトンの蟻はOLEDの左118×32ピクセルを盤面に使います。白いセルでは右、黒いセルでは左に向きを変えてセルの色を反転し、1セル進みます。盤面の端は上下左右でつながるトーラス境界です。蟻の数は `build.sh` の `LANGTON_ANT_COUNT` で指定します。OLEDのFPS設定（1、2、4、8、16、24 FPS）がセル更新速度になり、Fn2レイヤーのOLED FPSキーで調整できます。

以下はソースコードの初期値です。VIAで保存済みの値がある場合は、そちらが使われます。

| 設定 | 初期値 | 動作 |
|---|---:|---|
| OLEDモード | ライフゲーム | `--gif` でGIF、`--langton-ant` でラングトンの蟻を表示します。 |
| `OLED_ANIMATION_FPS` | 1 FPS | VIAでは1、2、4、8、16、24 FPSから選択できます。 |
| `LANGTON_ANT_COUNT` | 1匹 | `build.sh` の値を変更して、ラングトンの蟻の数を1〜255匹で指定します。 |
| `OLED_BRIGHTNESS` | 0 | OLEDの明るさ。VIAのOLEDメニューで0〜255に変更できます。 |
| `ORBA_OLED_IDLE_TIMEOUT_MS` | 240000 ms（4分） | 無操作が続くとOLEDを消灯し、アニメーションも停止します。 |
| `OLED_TIMEOUT` | 0 | QMK標準のOLEDタイムアウトは無効ですが、上記の独自タイムアウトは動作します。 |
| `OLED_UPDATE_PROCESS_LIMIT` | 16 | 1回のOLED更新処理で描画するブロック数の上限です。 |
| `RGB_MATRIX_MAXIMUM_BRIGHTNESS` | 150 | キー下LEDの最大輝度です。 |
| `RGB_MATRIX_SLEEP` | 有効 | USBサスペンド中はキー下LEDを消灯します。OLEDもQMK標準処理で消灯し、USB復帰までキー入力は通常処理されません。 |
| `ORBA_RGB_IDLE_TIMEOUT_ENABLED` | 1（有効） | 無操作時のキー下LED自動消灯を有効にします。 |
| `ORBA_RGB_IDLE_TIMEOUT_MS` | 360000 ms（6分） | 無操作が続くとキー下LEDを消灯し、次の操作で復帰します。OLEDの消灯時間とは別です。 |
| `ORBA_RGB_LONG_PRESS_MS` | 450 ms | `RGB Layer`キーをこの時間以上押すと長押しとして扱います。 |
| 大型エンコーダー解像度 | 4 | `build.sh` で設定。4は1クリックにつき1入力、2は1クリックにつき2入力です。 |

## VIAで設定する

1. [usevia.app](https://usevia.app/) のSettingsでDesignタブを有効にします。
2. Designタブで `via-definition.json` をDraft Definitionとして読み込みます。
3. Keymapタブでキーボードに接続します。

主なメニューと機能は次のとおりです。

- **Layer Indicator**: アクティブレイヤーを示すLEDの割り当て、FPS別Color Code（00〜07）、Brightness（0〜255）を設定します。初期色コードは1/2/4/8/16/24 FPSの順に00/01/02/03/04/05、Brightnessは31です。Color Code 00の初期色は`#C0FFEE`です。レイヤー1はLED 00・04・08・12、レイヤー2はLED 01・05・09・13が初期値で、レイヤー0/3はLED 12/15のままです。各レイヤーの4つのLEDはVIAで変更できます。既存のVIA設定は、従来の4段階の設定を維持し、新しいFPSにはColor Code 04/05を割り当てます。
- **OLED**: Brightness（0〜255）とFPS（1、2、4、8、16、24）を設定します。現在値も表示します。
- **RGB Layer Key**: `RGB Layer`キーの短押し・長押しの動作を設定します。初期値は短押しでBase/Fn2切り替え、450ms以上の長押しでキー下RGB MatrixのON/OFFです。消灯中にキーを押すと再点灯します。
- **Color Codes**: 8つの色コードの色とBrightnessを設定します。
- **LED RGB**: LED 00〜15それぞれのRed、Green、Blue（各0〜255）を設定します。現行実装は通常のRGB Matrix効果を黒背景に置き換え、個別LED色とアクティブレイヤー表示を描画します。
- **Sequences**: Sequence 00〜03に、それぞれ最大4つの操作を設定します。レイヤー切り替え、OrbaのLED操作、A/B/C/1、Enter、Escape、Tab、Backspace、Space、矢印キーなどを選べます。

LED番号は各キーの行ごとに左から順に割り当てています。

| キーの行 | LED番号 |
|---|---|
| 上段 | 00〜03 |
| 2段目 | 04〜07 |
| 3段目 | 08〜11 |
| 下段 | 12〜15 |

Keymapでは、`Select Key LED 00`〜`15`で対象LEDを選び、`Color 00`〜`07`で選んだ色を適用します。`Key LED Toggle`は選択中LEDの上書きを切り替え、`Key LED Clear`はすべてのLED上書きを解除します。`Seq. 00`〜`03`を割り当てると、対応するシーケンスを実行できます。

VIAで変更したカラーコードやLED設定は再起動後も保持されます。OLED FPSの変更（VIAまたはキー操作）とKeymapのLED色変更は動作中のみ有効です。再起動時は既定FPSになり、LED色は保存済みのLED設定に戻ります。選択中のLED番号は保存されず、起動時はLED 00になります。ファームウェア更新後にVIAのメニューが表示されない場合は、最新のDraft Definitionを読み込み直してください。

## キーとエンコーダー

4レイヤーの初期キー割り当ては [VIAキーマップJSON](../via/doio_kb16_01_rev2_custom.layout_2.json) の `layers` に合わせています。JSONは各レイヤーを20要素で記録していますが、キーボードの物理キーは19個のため、最後の未使用位置は除いています。`MACRO(0)`〜`MACRO(3)`のキー割り当ては含めていますが、マクロの中身はVIAで別途保存する必要があります。1つ目のエンコーダーは全レイヤーで反時計回りにマクロ0、時計回りにマクロ1を呼び出します。2つ目はFn1以外でCtrl+PageUp／Ctrl+PageDown、Fn1でBackslash／Right Bracketです。3つ目はマウスホイール上下で、Fn／Fn2ではBaseレイヤーの動作を引き継ぎます。キー割り当てやレイヤー構成は `keymap/keymap.c` で変更します。

QMK標準の`RM_TOGG`（RGB Matrix ON/OFF）、`RM_NEXT`（効果切替）、`RM_SPDD`/`RM_SPDU`（速度）、`RM_SATD`/`RM_SATU`（彩度）、`RM_VALD`/`RM_VALU`（明るさ）は、設定変更をEEPROMに保存するキーコードです。現在の初期4レイヤーには割り当てていません。VIAでこれらを割り当てて使う場合、QMKは更新をまとめて遅延保存することがあるため、キーを押した回数と実際の書き込み回数は一致しません。OLED FPSキーとOrbaのColorキーによる変更はEEPROMに保存しません。

## ホスト連携

LED操作はVIA raw-HIDまたはUSB-MIDI SysExから行えます。SysExのRGB値は0〜127で指定し、ファームウェアが0〜254に拡大します。

| SysExコマンド | 動作 |
|---|---|
| `F0 7D 4F 01 <led> <r> <g> <b> F7` | LEDを設定 |
| `F0 7D 4F 02 <led> F7` | 指定LEDの上書きを解除 |
| `F0 7D 4F 03 F7` | すべてのLED上書きを解除 |
| `F0 7D 4F 10 <line> <text...> F7` | OLEDテキストを受信（行0〜3、各最大21文字） |
| `F0 7D 4F 11 F7` | OLEDテキストを消去 |

OLEDテキストの受信処理はありますが、現在の描画処理ではテキストをOLEDに表示しません。
