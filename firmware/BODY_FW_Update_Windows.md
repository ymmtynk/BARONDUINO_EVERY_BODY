# BODY ファームウェアの書き込み・更新手順（Windows）

新しいPCへの移行時、または数か月ぶりに作業するときの再開用メモです。対象は BODY Rev.A4 / CH552G。HEAD（ATmega4809）へのスケッチ書き込みとは別の作業です。

## 最初に読む：毎回つまずきやすい点

- **空のCH552GはCOMポートに出ません。** ROMブートローダーをUSBで直接探して書き込みます。
- **BODYの更新では、Arduino IDEのボードを手動で「CH552 Board」にします。** BODYをつなぐと「BARONDUINO Every」が自動選択される場合がありますが、それはHEAD用です。
- **USB Settingsは書き込むファームの版で異なります。** 下の対応表を確認してください。ボードを切り替えた後も確認します。
- WindowsのCH55xDuino 0.0.26では `sdcc.sh` のBash配列でコンパイルが止まる事例がありました。実機確認に使用した修正版を[tools/ch55xduino-windows](tools/ch55xduino-windows/)に保存しています。
- **ボードパッケージを更新・再インストールすると、ローカルの修正が失われる場合があります。**
- 1200 bpsによるブートローダー起動はBODY自身の更新用です。HEADへの通常の書き込みには使いません。

## 1. 対応するファームと確認済み環境

| 項目 | 公開中 Rev.5 | Rev.6 / Rev.7 の開発時記録 |
| --- | --- | --- |
| ソース | [Rev.5スケッチ](baronduino_body_rev5/baronduino_body_rev5.ino) | 未公開。専用PID承認・pid.codesでのマージ後に公開予定 |
| ボード | CH552 Board | CH552 Board |
| Clock Source | 24 MHz (internal), 5V | 同左 |
| Upload method | USB | 同左 |
| USB Settings | **Default CDC** | **USER CODE w/ 148B USB ram** |
| アプリ動作中のVID:PID | 1209:C550（共用開発用PID） | 1209:BA20 |
| WindowsハードウェアIDの版 | このメモでは未確認 | Rev.7: REV_0007 / Rev.6: REV_0101 |
| BODY A4実機での確認 | 未確認 | Rev.7で2026-12-09に確認済み |

Rev.6 / Rev.7の設定は将来の再現用記録です。公開中のRev.5にそのまま適用しないでください。

2026-12-09の確認環境はWindows、Arduino IDE 2.x、CH55xDuino 0.0.26、MCS51Tools 2026.07.10、ローカル修正済みsdcc.shです。Windows・IDEの正確な版は未記録です。Rev.7でBODYへの書き込み、HEADへのBlink書き込み、双方向シリアル通信、HEAD未装着検出、J2経由のHEAD書き込みを確認しました。HEADは手持ちの基板で、A11の5枚シートは対象外です。

## 2. 新しいPCの準備（PCごとに1回）

### 2-1. Arduino IDEとCH55xDuino

1. [Arduino IDE](https://www.arduino.cc/en/software/) 2.xをインストールします。
2. 「ファイル」→「基本設定」→「追加のボードマネージャのURL」に以下を追加します。

   `https://raw.githubusercontent.com/DeqingSun/ch55xduino/ch55xduino/package_ch55xduino_mcs51_index.json`

3. ボードマネージャで「CH55xDuino」を検索し、確認済み環境を再現する場合は **0.0.26** を選びます。
4. ボードを **CH55x Boards → CH552 Board** にします。
5. ファームのソースを開き、上の表に従ってクロック・USB Settingsを選びます。

[上流の導入手順](https://github.com/DeqingSun/ch55xduino)も参照してください。

### 2-2. Windowsのsdcc.sh修正

2026-12-09に[上流のボードパッケージ一覧](https://github.com/DeqingSun/ch55xduino/blob/ch55xduino/package_ch55xduino_mcs51_index.json)を確認した時点でも、掲載されている最新コアは0.0.26 / MCS51Tools 2026.07.10でした。[上流のsdcc.sh](https://github.com/DeqingSun/ch55xduino/blob/ch55xduino/ch55xduino/tools/wrapper/sdcc.sh)にもBash配列が残っていました。

同じ不具合は上流の[Issue #192](https://github.com/DeqingSun/ch55xduino/issues/192)で報告され、[PR #194](https://github.com/DeqingSun/ch55xduino/pull/194)に修正が提出されています。2026-12-09時点では未マージです。**修正が取り込まれ、インストールするコア・ツールの配布版に含まれれば、この差し替えは不要です。** マージだけでは既存のインストール済みファイルは更新されません。修正済み配布版を確認したら、この節に最初の修正済み版と「その版以降は差し替え不要」を追記します。

WindowsではこのスクリプトがBusyBox ashで実行され、配列構文で文法エラーになった記録があります。該当環境を再現する場合：

1. Arduino IDEを終了します。
2. 以下のファイルを `sdcc.sh.original` などの名前でバックアップします。

   `%LOCALAPPDATA%\Arduino15\packages\CH55xDuino\tools\MCS51Tools\2026.07.10\wrapper\sdcc.sh`

3. [保存済みの修正版sdcc.sh](tools/ch55xduino-windows/sdcc.sh)をダウンロードし、元の場所に **sdcc.shという名前** で置きます。GitHubのHTMLページを保存せず、「Raw」からファイルの内容を保存してください。`sdcc.sh.txt` になっていないことも確認します。
4. IDEを起動し、もう一度コンパイルします。

ポータブル環境などではArduino15の場所が異なる場合があります。詳細なコンパイルログに出る実際のパスを確認してください。更新後の別バージョンへこのファイルを機械的に上書きせず、不具合が残っているか確認します。

修正内容は、前処理用の引数をBash配列ではなく位置パラメータで組み直し、`-c`・`-MMD` を除外、`-MF` のみ次の引数も除外するものです。元のスクリプト全体をPOSIX sh対応に書き換えたものではありません。出典・ライセンス・確認範囲は[同梱メモ](tools/ch55xduino-windows/README.md)を参照してください。

### 2-3. ROMブートローダー用のドライバー（Zadig）

1. [Zadig公式サイト](https://zadig.akeo.ie/)からZadigを入手します。
2. BODYの **BT1の2穴をショートしたまま** USBを接続します。ブートローダーを選択できる状態に保つための操作です。
3. Zadigで「Options」→「List All Devices」を有効にします。
4. CH552GのROMブートローダーを選択します。表示名は「USB Module」「Unknown Device」など、**USB IDは4348:55E0** です。
5. 対象IDを確認し、ドライバーを **libusb-win32** にして「Install Driver」を実行します。アプリ動作中のBODYのCDCポートや、ほかの機器は対象にしません。
6. デバイスマネージャーの「libusb-win32 devices」に、製造元WinChipHeadのデバイスが出ることを確認します。確認時の表示名は「Unknown Device #1」でした。

表示名は環境により変わるため、名前だけで判断しません。

## 3. 新品・空のBODYへ初めて書き込む

### 空のチップを故障と取り違えない

確認時には、空のCH552GがROMブートローダーとして列挙され、タイムアウトと再起動でWindowsの接続音・切断音が繰り返されました。**COMポートが出ないことだけでは故障ではありません。** ブートローダーとして認識されているかを確認します。これだけで基板の全機能が正常と確認できるわけではありません。

### 書き込み手順

1. HEADを外し、シリアルモニターなどBODYのポートを使うアプリを閉じます。
2. BODY用のスケッチを開きます。ボードを **CH552 Board** にし、対応表の設定を確認します。
3. BODYのUSBを抜いておきます。
4. IDEの「書き込み」を押します。コンパイル後、出力欄に **`No CH55x USB Found, retry...`** が出てUSBブートローダーを探し始めます。
5. 検索中にBODYをUSB接続します。タイミングが合わなければ、BT1の2穴をショートしたまま接続して再試行します。
6. **`Verify complete!!!` と `Reset OK`** を確認します。
7. BT1のショートを解除し、USBを挿し直します。

空のチップのブートローダーはArduino IDEのCOM一覧に出ません。初回はブートローダーをUSBで直接探すため、BODYのCOMポートを選択する必要はありません。IDEの表示だけで書き込み不能と判断せず、出力ログを確認してください。

## 4. 書き込み後の確認

1. デバイスマネージャーの「ポート（COMとLPT）」にCDCのCOMポートが現れることを確認します。
2. 「プロパティ」→「詳細」→「ハードウェアID」を確認します。Rev.7の確認時は `USB\VID_1209&PID_BA20&REV_0007` でした。**Rev.5はPID_C550なので、PID_BA20が出ないことを失敗扱いしません。**
3. Rev.7ではHEAD未装着時にBODYのPWR（緑）が点灯、BODYのHEAD（赤）が点滅することを確認しました。
4. 「BARONDUINO Every」というIDE上の表示は、インストール済みボード定義のVID/PID登録にも依存します。表示名だけで成功・失敗を判定しません。
5. HEADも確認する場合は、ボードをHEAD用の「BARONDUINO Every」に戻してBlinkを書き込み、シリアル通信を確認します。

## 5. 2回目以降の通常更新

1. HEADを外し、シリアルモニターなどを閉じます。
2. BODYを接続し、**ボードを手動でCH552 Boardに変更**します。自動選択された「BARONDUINO Every」のまま進めないでください。
3. 対象ファームのUSB Settingsとクロックを再確認します。ボード切り替えで設定が戻る場合があります。
4. BODYのCOMポートを選びます。
5. 「書き込み」を押します。1200 bpsのポート操作でBODYのブートローダーに入り、書き込みが進みます。
6. `Verify complete!!!` / `Reset OK` を確認し、USBを挿し直します。更新後はCOM番号が変わる場合があります。

現在入っているファームが1200 bps起動に対応しない場合や、COMが出ない場合は、次の復旧手順を使います。

## 6. COMが出ない・通常更新できないときの復旧

1. BODYのUSBを抜きます。
2. CH552 Boardと対象ファームの設定を確認して「書き込み」を実行します。
3. ブートローダーの検索が始まったら、**BT1の2穴をショートしたままUSBを接続**します。
4. 書き込み成功のログを確認し、ショートを解除して挿し直します。
5. ブートローダーが「!」付きで出る場合は、Zadigの手順を確認します。

アプリのCOMポートに依存せず、ROMブートローダーから書き直すための手順です。

## 7. 症状から調べる

| 症状 | 確認・対処 |
| --- | --- |
| 新品で接続音が繰り返され、COMが出ない | ROMブートローダーのIDを確認し、初回書き込みへ。COMが出ないだけで故障扱いしない |
| 「ほかのデバイス」に「!」付きで出る | ROMブートローダーのドライバーを確認。4348:55E0を対象にZadigでlibusb-win32を導入 |
| sdcc.shの構文エラー | 0.0.26 / MCS51Toolsの版と修正版の配置を確認。パッケージ更新後は修正が消えていないか確認 |
| USER CODEを選べというコンパイルエラー | Rev.6以降ならUSB SettingsをUSER CODE w/ 148B USB ramへ。Rev.5はDefault CDC |
| No CH55x USB Foundが続く | BT1をショートしてUSB接続し、ドライバーも確認 |
| BODY更新なのにAVR用のコンパイルが走る | ボードがHEAD用になっている。CH552 Boardを手動選択 |
| 更新時にCOMが使用中 | シリアルモニター・端末ソフトなどを閉じる |
| 更新後に元のCOM番号が見つからない | デバイスマネージャーで挿し直し前後を比較。別の番号になっていないか確認 |
| IDEにBARONDUINO Everyと表示されない | ボード定義のVID/PID登録を確認。ハードウェアID・書き込みログでも判定 |
| 接続が極端に短い周期で切れ、PWRもちらつく | データ対応USBケーブル・電源・はんだ付けを確認。電源を外して+5V/GND短絡、U1周辺、D1の向き、USB D+/D−配線を点検 |

## 8. 次回のために残す記録

作業が成功したら、Windows・Arduino IDE・CH55xDuino・MCS51Toolsの版、ファームの版とコミット、USB Settings、ハードウェアID、コンパイルと書き込みのログを記録します。コンパイラの修正を入れた場合は、そのファイルと出典も残してください。

この手順は2026-12-09のWindows実機確認と開発記録を整理したものです。macOS/Linuxでの書き込み手順は検証していません。
