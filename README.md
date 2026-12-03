# BARONDUINO EVERY BODY

[English](README.en.md)

**USB-C / SerialUPDI / USB serial interface for BARONDUINO Every**

HEADの開発・書き込み・シリアル通信を担当するBODYの公式公開リポジトリです。

HEADとArduinoボード定義については[BARONDUINO Everyプロジェクト](https://github.com/ymmtynk/BARONDUINO_EVERY)を、使用方法は[スタートアップガイド](https://baronduino.uk/every/start/)をご覧ください。

<img src="https://raw.githubusercontent.com/ymmtynk/BARONDUINO.uk/main/assets/product/body_ped_t_s.png" alt="BODY assembled illustration" width="400">

*実装イメージ / Assembled illustration*

製品外形寸法の設計目安は31 × 28 × 約8 mm（ペデスタル込み、突起部・取付用スペーサーを除く）。基板厚1.6 mm、[ペデスタルSTEP](hardware/pedestal/BARONDUINO_EVERY_BODY_RevA4_pedestal.step)の高さは最大4.25 mmです。

Rev.A4ではHEADのUART配線を修正しています。埋め込み前は5本のポゴピンでHEADと接続し、埋め込み後はJ2からHEADのデバッグ端子を介してUPDIおよびUARTにアクセスできます。[ハードウェア仕様・設計データ](hardware/)

HEADを埋め込み先から給電している場合、FW更新のみならGND・UPDIの2本で接続できます。シリアル通信も利用する場合はRX・TXを追加します。5V端子は接続不要です。

## Features / 機能

- CH552GによるUSB CDCインターフェース
- SerialUPDI: 115200 bps, 8E2 (PROG LED)
- シリアルモニター： 8N1 (MON LED)
- ホストからの通信が約1秒途絶えるとMONハードウェアモードへ自動復帰
- HEADの装着検出と状態表示
- 1200 bpsでのポート操作はBODYのブートローダーを起動します。HEADへの書き込みには使用しないでください。

## Development status / 開発状況

Rev.A4の編集可能なハードウェア設計データとファームウェアRev.5を公開しています。試作BODY、HEAD A8、ファームウェアRev.4の組み合わせで、Arduino IDEからの書き込みとシリアルモニターへの自動復帰を確認済みです。Rev.5はコメントのみの変更で、実行コードに変更はありません。Rev.A4の回路と主要機能は電気的に等価な試作回路で検証済みです。最終版Rev.A4基板の製造・実機評価は未実施です。Rev.A3の製造データは公開していません。

開発用USB VID/PID：1209:C550（ch55xduino共用PID）。専用PIDは未割当です。

## Source and licenses / 公開対象

| 公開対象 | 格納先 | ライセンス |
|---|---|---|
| BODY hardware Rev.A4 | [hardware](hardware/) | [CERN-OHL-P-2.0](LICENSE-HARDWARE) |
| Original BODY firmware Rev.5 | [firmware](firmware/) | [MIT](LICENSE-FIRMWARE) |

サードパーティーの構成要素には、それぞれのライセンスが適用されます。HEADの製造データは本リポジトリの公開対象外です。

ArduinoはArduino S.r.l.の商標です。本プロジェクトは独立したものであり、Arduinoとの提携・公認関係はありません。

Copyright (c) 2026 Takashi Yamamoto.
