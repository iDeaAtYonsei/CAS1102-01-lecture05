#pragma once
#include <string>

#void decode_steganography(int image_data[], int data_size, std::string key);
#include <iostream>
#include <vector>
#include <string>
using namespace std;

/**
 * 解码函数
 * 参数:
 *   - image_data: 灰度图像的像素数组
 *   - key: 解码所需的密钥
 *   - start_index: 起始索引
 * 返回:
 *   - 解码后的消息字符串
 */
string decode_steganography(const vector<int>& image_data, const string& key, int start_index) {
    if (image_data.empty() || key.empty()) return "";

    int N = static_cast<int>(image_data.size());
    int idx = ((start_index % N) + N) % N; // 保证合法索引
    int kpos = 0;
    string msg;

    const int MAX_ITER = N * 5 + 1000; // 防止死循环

    for (int iter = 0; iter < MAX_ITER; ++iter) {
        int jump = static_cast<unsigned char>(key[kpos]);
        idx = (idx + jump) % N;

        int val = image_data[idx];
        if (val == 0) break; // 终止符

        msg.push_back(static_cast<char>(val));
        kpos = (kpos + 1) % static_cast<int>(key.size());
    }

    return msg;
}

int main() {
    // === 这里实际运行时，仓库会给定 image_data 和参数 ===
    // 你只需要保证 decode_steganography 正确就行。
    // 下面是一个小测试示例：
    vector<int> image(2000, 240);
    string key = "abcd";
    int start = 1000;

    // 模拟埋入 "Goodbye!"
    image[1071] = 'G';
    image[1182] = 'o';
    image[1292] = 'o';
    image[1407] = 'd';
    image[1505] = 'b';
    image[1602] = 'y';
    image[1703] = 'e';
    image[1800] = '!'; 
    image[1900] = 0; // terminator

    string decoded = decode_steganography(image, key, start);
    cout << "Decoded message: " << decoded << endl;

    return 0;
}
