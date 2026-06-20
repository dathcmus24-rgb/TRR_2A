# Thuật toán trên đồ thị và cây bằng C++

Repository này tổng hợp các thuật toán cơ bản trên đồ thị và cây, được cài đặt bằng C++ nhằm phục vụ học tập, ôn tập và thực hành môn Cấu trúc dữ liệu \& Giải thuật / Lý thuyết đồ thị.

Các chương trình được viết theo hướng dễ đọc, dễ chạy thử và bám sát các bước thuật toán thường dùng trong bài giảng: duyệt đồ thị, tìm cây khung, tìm đường đi ngắn nhất, kiểm tra Euler, Hamilton và duyệt cây.

## Nội dung chính

|Nhóm thuật toán|Thuật toán|Thư mục / file|
|-|-|-|
|Duyệt đồ thị|BFS|`BFS/bfs.cpp`|
|Duyệt đồ thị|DFS không đệ quy|`DFS/dfs.cpp`|
|Duyệt đồ thị|DFS đệ quy|`DFS\_RECURSION/dfs\_dequy.cpp`|
|Cây khung|Cây khung bằng BFS|`BFS\_CAYKHUNG/bfs\_caykhung.cpp`|
|Cây khung|Cây khung bằng DFS|`DFS\_CAYKHUNG/dfs\_caykhung.cpp`|
|Cây khung nhỏ nhất|Kruskal|`KRUSKAL/kruskal.cpp`|
|Cây khung nhỏ nhất|Prim|`PRIM/prim.cpp`|
|Đường đi ngắn nhất|Dijkstra|`DIJKSTRA/dijkstra.cpp`|
|Đường đi ngắn nhất|Bellman-Ford|`BELLMAN-FORD/bellmanford.cpp`|
|Đường đi ngắn nhất|Floyd-Warshall|`FLOYD/floyd.cpp`|
|Chu trình / đường đi đặc biệt|Euler và nửa Euler|`EULER/euler.cpp`|
|Chu trình đặc biệt|Hamilton|`HAMILTON/hamilton.cpp`|
|Cây|Duyệt cây|`DUYETCAY/duyetcay.cpp`|

## Giới thiệu các thuật toán

### 1\. BFS - Breadth First Search

BFS là thuật toán duyệt đồ thị theo chiều rộng. Thuật toán bắt đầu từ một đỉnh nguồn, sau đó lần lượt thăm các đỉnh kề gần nhất trước khi đi xa hơn.

Ứng dụng thường gặp:

* Duyệt các đỉnh trong đồ thị.
* Tìm đường đi ngắn nhất theo số cạnh trong đồ thị không trọng số.
* Kiểm tra liên thông.
* Xây dựng cây khung theo BFS.

### 2\. DFS - Depth First Search

DFS là thuật toán duyệt đồ thị theo chiều sâu. Từ một đỉnh, thuật toán đi sâu nhất có thể theo một nhánh rồi quay lui để duyệt các nhánh còn lại.

Repository có hai phiên bản:

* DFS đệ quy.
* DFS không đệ quy sử dụng `stack`.

Ứng dụng thường gặp:

* Kiểm tra liên thông.
* Tìm thành phần liên thông.
* Xây dựng cây khung theo DFS.
* Là nền tảng cho nhiều thuật toán nâng cao trên đồ thị.

### 3\. Cây khung bằng BFS và DFS

Cây khung của một đồ thị liên thông là cây chứa tất cả các đỉnh của đồ thị và có đúng `n - 1` cạnh.

Hai phương pháp được cài đặt:

* Cây khung BFS: chọn cạnh theo thứ tự duyệt rộng.
* Cây khung DFS: chọn cạnh theo thứ tự duyệt sâu.

Chương trình có kiểm tra trường hợp đồ thị không liên thông. Nếu đồ thị không liên thông thì không tồn tại cây khung đi qua toàn bộ đỉnh.

### 4\. Euler và nửa Euler

Thuật toán Euler dùng để tìm đường đi hoặc chu trình đi qua mỗi cạnh đúng một lần.

Điều kiện với đồ thị vô hướng:

* Đồ thị có chu trình Euler nếu liên thông và mọi đỉnh đều có bậc chẵn.
* Đồ thị có đường đi Euler nếu liên thông và có đúng hai đỉnh bậc lẻ.

Chương trình kiểm tra điều kiện trước khi tìm đường đi hoặc chu trình Euler.

### 5\. Hamilton

Chu trình Hamilton là chu trình đi qua mỗi đỉnh đúng một lần và quay lại đỉnh xuất phát.

Thuật toán được cài đặt bằng phương pháp quay lui. Cách tiếp cận này phù hợp với đồ thị có số lượng đỉnh nhỏ do độ phức tạp lớn.

### 6\. Dijkstra

Dijkstra dùng để tìm đường đi ngắn nhất từ một đỉnh nguồn đến các đỉnh còn lại trong đồ thị có trọng số không âm.

Đặc điểm cài đặt:

* Sử dụng `priority\_queue` để tối ưu việc chọn đỉnh có khoảng cách nhỏ nhất.
* Không áp dụng cho cạnh có trọng số âm.
* Có truy vết đường đi từ đỉnh nguồn đến từng đỉnh.

### 7\. Bellman-Ford

Bellman-Ford cũng dùng để tìm đường đi ngắn nhất từ một đỉnh nguồn, nhưng có thể xử lý cạnh có trọng số âm.

Đặc điểm cài đặt:

* Dùng danh sách cạnh.
* Có khả năng phát hiện chu trình âm đi được từ đỉnh nguồn.
* Có truy vết đường đi.

### 8\. Floyd-Warshall

Floyd-Warshall dùng để tìm đường đi ngắn nhất giữa mọi cặp đỉnh trong đồ thị.

Đặc điểm cài đặt:

* Sử dụng quy hoạch động.
* Phù hợp khi cần khoảng cách ngắn nhất giữa tất cả các cặp đỉnh.
* Có ma trận truy vết đường đi.
* Có kiểm tra chu trình âm.

### 9\. Kruskal

Kruskal là thuật toán tìm cây khung nhỏ nhất của đồ thị vô hướng có trọng số.

Ý tưởng chính:

1. Sắp xếp các cạnh theo trọng số tăng dần.
2. Lần lượt chọn cạnh nhỏ nhất không tạo chu trình.
3. Dừng khi cây khung có đủ `n - 1` cạnh.

Chương trình sử dụng cấu trúc DSU (Disjoint Set Union) với nén đường đi và gộp theo kích thước.

### 10\. Prim

Prim là thuật toán tìm cây khung nhỏ nhất bằng cách mở rộng dần tập đỉnh đã chọn.

Ý tưởng chính:

1. Bắt đầu từ một đỉnh bất kỳ.
2. Mỗi bước chọn cạnh nhỏ nhất nối từ tập đỉnh đã chọn sang một đỉnh chưa chọn.
3. Dừng khi tất cả các đỉnh đã được đưa vào cây khung.

Chương trình có kiểm tra đồ thị không liên thông và in tổng trọng số cây khung nhỏ nhất.

### 11\. Duyệt cây

Repository có cài đặt các phép duyệt cây cơ bản:

* Duyệt trước (Preorder): gốc trước, sau đó đến các cây con.
* Duyệt sau (Postorder): duyệt các cây con trước, gốc sau.
* Duyệt trong (Inorder): chỉ áp dụng cho cây nhị phân.

Nếu cây không phải cây nhị phân, chương trình sẽ thông báo không thể duyệt theo thứ tự Inorder.

## Cấu trúc thư mục

```text
.
├── BELLMAN-FORD/
│   └── bellmanford.cpp
├── BFS/
│   └── bfs.cpp
├── BFS\_CAYKHUNG/
│   └── bfs\_caykhung.cpp
├── DFS/
│   └── dfs.cpp
├── DFS\_CAYKHUNG/
│   └── dfs\_caykhung.cpp
├── DFS\_RECURSION/
│   └── dfs\_dequy.cpp
├── DIJKSTRA/
│   └── dijkstra.cpp
├── DUYETCAY/
│   └── duyetcay.cpp
├── EULER/
│   └── euler.cpp
├── FLOYD/
│   └── floyd.cpp
├── HAMILTON/
│   └── hamilton.cpp
├── KRUSKAL/
│   └── kruskal.cpp
└── PRIM/
    └── prim.cpp
```

## Yêu cầu môi trường

* Trình biên dịch C++ hỗ trợ C++17.
* Có thể dùng `g++`, MinGW, Visual Studio Code, Code::Blocks hoặc các IDE C++ tương đương.

## Cách biên dịch và chạy

Biên dịch một file bất kỳ bằng `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic BFS/bfs.cpp -o bfs
```

Chạy chương trình:

```bash
./bfs
```

Ví dụ với Dijkstra:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic DIJKSTRA/dijkstra.cpp -o dijkstra
./dijkstra
```

Trên Windows, có thể chạy file `.exe` sau khi biên dịch:

```bash
dijkstra.exe
```

## 

