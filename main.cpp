#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb/stb_image.h"

void decode_steganography(int image_data[], int data_size, std::string key) {

    int currentIndex = 1000; // 강의 자료에 명시된 시작 인덱스

    // TODO: Implement the solve_steganography function.
    /**
     * Implement a loop to decrypt the message, starting from index 1000.
     *
     * Every character is just a number (its ASCII code).
     * Type casting allows you to switch between these two views.
     *
     * - To get a number from a character: (int)key_char
     * Example: (int)'A' results in the integer 65.
     * - To get a character from a number: (char)secret_value
     * Example: (char)65 results in the character 'A'.
     *
     * The decryption process is as follows:
     * - Use the ASCII value of the repeating `key` characters to determine the jump distance.
     * (Hint: use the modulo '%' operator).
     * - Update your current index with the jump distance, then read the value from `image_data`.
     * Remember to always stay within the array bounds!
     * - If the value is 0, stop the loop. Otherwise, cast the value to a `char` and print it.
     */

    // ----- 아래 내용을 추가/구현합니다 -----

    // key 문자열의 인덱스를 추적하기 위한 변수
    int keyIndex = 0;

    // 무한 루프를 만들어 종료 조건을 만날 때까지 반복
    while (true) {
        // 1. 배열의 범위를 벗어나는지 확인 (안전장치)
        if (currentIndex < 0 || currentIndex >= data_size) {
            std::cout << "\n[Error] Index out of bounds.";
            break;
        }

        // 2. 현재 위치에서 숨겨진 숫자 값을 읽어오기
        int secret_value = image_data[currentIndex];

        // 3. 읽어온 값이 0이면 메시지의 끝이므로 루프 종료
        if (secret_value == 0) {
            break;
        }

        // 4. 숫자를 문자로 변환하여 바로 출력
        std::cout << (char)secret_value;

        // 5. 다음 위치를 계산
        // 모듈로(%) 연산자를 사용해 key를 순환하며 현재 key 문자를 가져오기
        char current_key_char = key[keyIndex % key.length()];
        
        // key 문자의 아스키 값을 점프 거리로 사용
        int jump_distance = (int)current_key_char;
        
        // 현재 위치에 점프 거리를 더해 다음 위치 업데이트
        currentIndex += jump_distance;

        // 6. 다음 key 문자를 사용하기 위해 keyIndex 증가
        keyIndex++;
    }
}

// DO NOT EDIT THE MAIN FUNCTION
int main() {
    const char* image_path = "secret.png";
    int width, height, channels;

    unsigned char* img_data_char = stbi_load(image_path, &width, &height, &channels, 1);

    int data_size = width * height;

    int* image_data_int = new int[data_size];
    for (int i = 0; i < data_size; ++i) {
        image_data_int[i] = (int)img_data_char[i];
    }

    stbi_image_free(img_data_char);

    std::string user_key;
    std::cout << "Of the four pillars of OOP, what is the principle of separating interface and implementation? (First letter capitalized): ";
    std::cin >> user_key;

    std::cout << "------------------------------------------" << std::endl;
    decode_steganography(image_data_int, data_size, user_key);
    std::cout << "\n------------------------------------------" << std::endl;

    delete[] image_data_int;

    return 0;
}