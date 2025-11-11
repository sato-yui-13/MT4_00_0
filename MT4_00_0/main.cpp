#include <Novice.h>
#include <cmath>

const char kWindowTitle[] = "MT2_00Basic";

//----------------------------------------------
// Quaternion構造体
//----------------------------------------------
struct Quaternion {
    float x, y, z, w;
};

//----------------------------------------------
// Quaternionの積
//----------------------------------------------
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
    Quaternion result;
    result.w = lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z;
    result.x = lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y;
    result.y = lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x;
    result.z = lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w;
    return result;
}

//----------------------------------------------
// 単位Quaternionを返す
//----------------------------------------------
Quaternion IdentityQuaternion() {
    return { 0.0f, 0.0f, 0.0f, 1.0f };
}

//----------------------------------------------
// 共役Quaternionを返す
//----------------------------------------------
Quaternion Conjugate(const Quaternion& q) {
    return { -q.x, -q.y, -q.z, q.w };
}

//----------------------------------------------
// ノルムを返す
//----------------------------------------------
float Norm(const Quaternion& q) {
    return std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
}

//----------------------------------------------
// 正規化Quaternionを返す
//----------------------------------------------
Quaternion Normalize(const Quaternion& q) {
    float n = Norm(q);
    if (n == 0.0f) return { 0.0f, 0.0f, 0.0f, 0.0f };
    return { q.x / n, q.y / n, q.z / n, q.w / n };
}

//----------------------------------------------
// 逆Quaternionを返す
//----------------------------------------------
Quaternion Inverse(const Quaternion& q) {
    float n = Norm(q);
    if (n == 0.0f) return { 0.0f, 0.0f, 0.0f, 0.0f };
    Quaternion conj = Conjugate(q);
    float invNormSq = 1.0f / (n * n);
    return { conj.x * invNormSq, conj.y * invNormSq, conj.z * invNormSq, conj.w * invNormSq };
}

//----------------------------------------------
// 左に数値、右にラベルを整列表示
//----------------------------------------------
void DrawQuaternionRow(int x, int y, const Quaternion& q, const char* label) {
    Novice::ScreenPrintf(x, y, "%6.2f  %6.2f  %6.2f  %6.2f", q.x, q.y, q.z, q.w);
    Novice::ScreenPrintf(x + 260, y, ": %s", label);
}

//----------------------------------------------
// メイン処理
//----------------------------------------------
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

    Novice::Initialize(kWindowTitle, 1280, 720);

    char keys[256] = { 0 };
    char preKeys[256] = { 0 };

    Quaternion q1 = { 2.0f, 3.0f, 4.0f, 1.0f };
    Quaternion q2 = { 1.0f, 3.0f, 5.0f, 2.0f };

    Quaternion identity = IdentityQuaternion();
    Quaternion conj = Conjugate(q1);
    Quaternion inv = Inverse(q1);
    Quaternion normal = Normalize(q1);
    Quaternion mul1 = Multiply(q1, q2);
    Quaternion mul2 = Multiply(q2, q1);
    float norm = Norm(q1);

    while (Novice::ProcessMessage() == 0) {
        Novice::BeginFrame();

        memcpy(preKeys, keys, 256);
        Novice::GetHitKeyStateAll(keys);

        int y = 20;
        DrawQuaternionRow(20, y, identity, "Identity"); y += 20;
        DrawQuaternionRow(20, y, conj, "Conjugate"); y += 20;
        DrawQuaternionRow(20, y, inv, "Inverse"); y += 20;
        DrawQuaternionRow(20, y, normal, "Normalize"); y += 20;
        DrawQuaternionRow(20, y, mul1, "Multiply(q1, q2)"); y += 20;
        DrawQuaternionRow(20, y, mul2, "Multiply(q2, q1)"); y += 20;

        Novice::ScreenPrintf(20, y, "%6.2f", norm);
        Novice::ScreenPrintf(280, y, ": Norm");

        if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) break;

        Novice::EndFrame();
    }

    Novice::Finalize();
    return 0;
}
