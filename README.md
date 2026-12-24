# 自由演習　グラフ探索の可視化（Step 1〜3）

`jiyu` ディレクトリで `make run` を実行する。上の階層の stack.c，queue.c と図1・図2の入力ファイルを使用する。

- Step 1　`./graph --cui bfs 0`，`./graph --cui dfs 0`，`./graph --cui dijkstra 0 5` で操作ごとの状態を出力する。
- Step 2　グラフとキュー・スタック・距離表を表示する。黒は訪問済み，灰色は待機中，二重丸は現在の頂点。最短経路は太線で示す。
- Step 3　始点・終点は左右の小さい数字をクリックして選ぶ。グラフの頂点からも左クリックで始点，右クリックで終点を指定できる。Space で再生・停止，左右キーで前後に移動，1〜3 で探索方法を切り替える。

C11，OpenGL，FreeGLUT，FreeType を使用。別の Ubuntu 24.04（WSLg）で開発用ヘッダがない場合は，最初に `make local` で作業フォルダ内に展開できる。通常の Ubuntu では build-essential，libglut-dev，libgl-dev，libglu1-mesa-dev，libfreetype-dev，fonts-noto-cjk が必要。
