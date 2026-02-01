# AirSlide - エアホッケーゲーム

## 概要

AirSlideは、ブラウザで動作するCPU対戦型エアホッケーゲームです。C++で実装されたゲームエンジンをWebAssembly (WASM) にコンパイルし、HTML5 Canvas で描画することで、高速で滑らかなゲーム体験を提供します。

### 特徴

- **WebAssembly による高速処理**: C++で実装された物理エンジンとAIロジック
- **3段階の難易度**: 初級・中級・上級のAIレベル
- **直感的な操作**: マウスのみで操作可能
- **クロスプラットフォーム**: モダンブラウザがあればどこでもプレイ可能

---

## 要件

### 開発環境

| 項目 | バージョン |
|------|-----------|
| Emscripten SDK | 3.0以上 |
| CMake | 3.16以上 |
| Python | 3.x（ローカルサーバー用） |

### 実行環境

- WebAssembly対応ブラウザ
  - Google Chrome 57+
  - Firefox 52+
  - Safari 11+
  - Microsoft Edge 16+

---

## 事前準備

### 1. Emscripten SDK のインストール

```bash
# リポジトリをクローン
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

# 最新版をインストール・有効化
./emsdk install latest
./emsdk activate latest

# 環境変数を設定（Windows）
emsdk_env.bat

# 環境変数を設定（Linux/macOS）
source ./emsdk_env.sh
```

### 2. CMake のインストール

- **Windows**: [CMake公式サイト](https://cmake.org/download/) からインストーラーをダウンロード
- **macOS**: `brew install cmake`
- **Linux**: `sudo apt install cmake`

---

## インストール

### 1. プロジェクトの取得

```bash
cd /path/to/your/workspace
# プロジェクトディレクトリに移動
cd airslide
```

### 2. ビルド

```bash
# Emscripten環境を有効化（Windows）
C:\emsdk\emsdk_env.bat

# ビルドディレクトリに移動
cd wasm-build

# CMake設定
emcmake cmake ..

# ビルド実行
emmake cmake --build .
```

ビルド成功後、`web/wasm/` ディレクトリに以下のファイルが生成されます：
- `airhockey.js` - JavaScript グルーコード
- `airhockey.wasm` - WebAssembly バイナリ

---

## 設定

### ゲームパラメータ

ゲームの各種パラメータは `src/core/Constants.h` で定義されています：

```cpp
// フィールドサイズ
FIELD_WIDTH = 800.0f;
FIELD_HEIGHT = 600.0f;

// 勝利条件
WINNING_SCORE = 7;

// 物理定数
FRICTION = 0.995f;          // 摩擦係数
WALL_RESTITUTION = 0.9f;    // 壁の反発係数
MALLET_RESTITUTION = 1.1f;  // マレットの反発係数
```

### AIレベル設定

| レベル | 反応遅延 | 移動速度 | 位置誤差 |
|--------|----------|----------|----------|
| 初級 | 0.3秒 | 300 | 50px |
| 中級 | 0.15秒 | 500 | 20px |
| 上級 | 0.05秒 | 700 | 5px |

---

## ゲームの起動手順

### ローカル環境での起動

```bash
# プロジェクトルートに移動
cd airslide

# Pythonの簡易HTTPサーバーを起動
python -m http.server 8080
```

ブラウザで以下のURLにアクセス：
```
http://localhost:8080/web/
```

### 注意事項

- `file://` プロトコルでは WASM ファイルを読み込めないため、必ず HTTP サーバー経由でアクセスしてください
- ポート8080が使用中の場合は、別のポート番号を指定してください

---

## 操作方法

### 基本操作

| 操作 | 方法 |
|------|------|
| マレット移動 | マウスカーソルを動かす |
| パックを打つ | マレットをパックにぶつける |

### ゲームルール

1. **目的**: パックを相手のゴール（画面上部）に入れる
2. **勝利条件**: 7点先取
3. **エリア制限**: 自分のマレットは画面下半分のみ移動可能

### 画面説明

- **緑のマレット**: プレイヤー（あなた）
- **赤のマレット**: CPU（対戦相手）
- **黄色のパック**: ボール

---

## フォルダ階層構造

```
airslide/
├── CMakeLists.txt          # CMakeビルド設定
├── README.md               # このファイル
├── BUILD.md                # ビルド手順（簡易版）
│
├── src/                    # C++ソースコード
│   ├── core/               # コアモジュール
│   │   ├── Constants.h     # ゲーム定数定義
│   │   ├── Types.h         # 型定義（GameState, AILevel等）
│   │   └── GameEngine.h    # ゲームエンジン（状態管理、スコア）
│   │
│   ├── physics/            # 物理エンジン
│   │   ├── Vector2D.h      # 2Dベクトルクラス
│   │   ├── CollisionDetector.h  # 衝突検出
│   │   └── PhysicsEngine.h # 物理計算・衝突応答
│   │
│   ├── entities/           # ゲームエンティティ
│   │   ├── Entity.h        # エンティティ基底クラス
│   │   ├── Puck.h          # パック（ボール）
│   │   └── Mallet.h        # マレット（プレイヤー/CPU操作）
│   │
│   ├── ai/                 # AIシステム
│   │   ├── AIStrategy.h    # AI戦略インターフェース
│   │   ├── AIController.h  # AIコントローラー
│   │   ├── BeginnerAI.h    # 初級AI
│   │   ├── IntermediateAI.h # 中級AI
│   │   └── AdvancedAI.h    # 上級AI
│   │
│   └── wasm/               # WebAssemblyブリッジ
│       └── AirHockeyEngine.cpp  # JS-C++インターフェース
│
├── web/                    # フロントエンド
│   ├── index.html          # メインHTML
│   ├── css/
│   │   └── style.css       # スタイルシート
│   ├── js/
│   │   ├── main.js         # エントリーポイント
│   │   ├── game.js         # ゲームロジック・WASMラッパー
│   │   ├── renderer.js     # Canvas描画
│   │   └── input.js        # マウス入力処理
│   └── wasm/               # ビルド出力（自動生成）
│       ├── airhockey.js    # WASMグルーコード
│       └── airhockey.wasm  # WASMバイナリ
│
└── wasm-build/             # CMakeビルドディレクトリ
```

### 主要ファイルの説明

| ファイル | 説明 |
|----------|------|
| `GameEngine.h` | ゲーム全体の状態管理、スコア、ラウンド制御 |
| `PhysicsEngine.h` | 衝突検出・応答、壁反射、物理シミュレーション |
| `AIController.h` | AIレベルに応じた戦略の切り替え |
| `AirHockeyEngine.cpp` | C++とJavaScript間のデータ受け渡し |
| `game.js` | WASMモジュールのラッパー、ゲームループ |
| `renderer.js` | Canvas APIを使用した描画処理 |

---

## 今後に向けた改善点

### 機能追加

1. **マルチプレイヤー対応**
   - WebSocket を使用したオンライン対戦
   - ローカル2人プレイ（キーボード分割）

2. **ゲームモード追加**
   - タイムアタックモード
   - トーナメントモード
   - プラクティスモード

3. **カスタマイズ機能**
   - マレット・パックのスキン選択
   - フィールドテーマの変更
   - BGM・効果音の追加

### 技術的改善

1. **パフォーマンス最適化**
   - WebGL による描画（Canvas 2D からの移行）
   - SIMD 命令の活用（WASM SIMD）

2. **AI強化**
   - 機械学習ベースのAI導入
   - プレイヤーの癖を学習する適応型AI

3. **UX改善**
   - チュートリアルの追加
   - リプレイ機能
   - 統計・実績システム

### バグ修正・安定性

1. 極端な速度でのパック挙動の安定化
2. モバイルデバイスでのタッチ操作最適化
3. 様々な画面サイズへのレスポンシブ対応強化

---

## ネクストアクション（デプロイと運用）

### 1. 静的ホスティングへのデプロイ

#### GitHub Pages

```bash
# gh-pagesブランチを作成
git checkout -b gh-pages

# webディレクトリの内容をルートに移動
cp -r web/* .

# コミット・プッシュ
git add .
git commit -m "Deploy to GitHub Pages"
git push origin gh-pages
```

設定: リポジトリ Settings > Pages > Source を `gh-pages` ブランチに設定

#### Netlify / Vercel

1. GitHubリポジトリを連携
2. ビルドコマンド: `cd wasm-build && emcmake cmake .. && emmake cmake --build .`
3. 公開ディレクトリ: `web`

#### AWS S3 + CloudFront

```bash
# S3バケットにアップロード
aws s3 sync web/ s3://your-bucket-name --delete

# CloudFrontキャッシュ無効化
aws cloudfront create-invalidation --distribution-id YOUR_DIST_ID --paths "/*"
```

### 2. 運用チェックリスト

- [ ] HTTPS の有効化（WASM 配信に必要）
- [ ] CORS ヘッダーの設定
- [ ] Content-Type の正しい設定
  - `.wasm` → `application/wasm`
  - `.js` → `application/javascript`
- [ ] キャッシュ戦略の設定
- [ ] エラーモニタリングの導入（Sentry等）
- [ ] アクセス解析の導入（Google Analytics等）

### 3. CI/CD パイプライン構築

```yaml
# .github/workflows/deploy.yml
name: Build and Deploy

on:
  push:
    branches: [main]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3

      - name: Setup Emscripten
        uses: mymindstorm/setup-emsdk@v12

      - name: Build WASM
        run: |
          mkdir -p wasm-build
          cd wasm-build
          emcmake cmake ..
          emmake cmake --build .

      - name: Deploy to GitHub Pages
        uses: peaceiris/actions-gh-pages@v3
        with:
          github_token: ${{ secrets.GITHUB_TOKEN }}
          publish_dir: ./web
```

### 4. 今後のロードマップ

| フェーズ | 内容 | 期間目安 |
|----------|------|----------|
| Phase 1 | バグ修正・安定化 | 1-2週間 |
| Phase 2 | 効果音・BGM追加 | 1週間 |
| Phase 3 | モバイル最適化 | 2週間 |
| Phase 4 | オンライン対戦実装 | 1ヶ月 |
| Phase 5 | ランキングシステム | 2週間 |

---

## ライセンス

MIT License

## 作者

Created with Claude Code

---

## トラブルシューティング

### WASMファイルが読み込めない

- HTTPサーバー経由でアクセスしているか確認
- ブラウザの開発者ツールでネットワークエラーを確認
- `.wasm` ファイルの MIME タイプが正しく設定されているか確認

### ビルドエラーが発生する

- Emscripten環境が正しく有効化されているか確認
- `emcc --version` でバージョンを確認
- CMake 3.16以上がインストールされているか確認

### ゲームが重い・カクつく

- ブラウザのハードウェアアクセラレーションを有効化
- 他のタブを閉じてメモリを解放
- 最新のブラウザにアップデート
