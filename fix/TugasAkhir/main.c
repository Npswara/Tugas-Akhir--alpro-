#include <stdio.h>
#include <string.h>
#include <math.h>

#define ENCODING_SIZE 128       // 128 angka ciri khas wajah (setara face_recognition di Python)
#define MAX_KNOWN_FACES 10      // Maksimal wajah yang dikenal
#define MAX_DETECTED_FACES 10   // Maksimal wajah terdeteksi dalam satu frame
#define THRESHOLD 0.6f          // Batas jarak wajah dianggap dikenali

typedef struct {
    int top, right, bottom, left;   // Posisi kotak wajah (analog face_locations)
    char name[50];                   // Nama hasil pengenalan
} FaceResult;

/* ---- load_known_faces ----
   Memuat foto referensi dan mengembalikan daftar encoding serta nama.
   Catatan: C tidak punya pustaka face_recognition, jadi encoding
   di sini disimulasikan dengan angka tetap, bukan hasil olah citra asli. */
int load_known_faces(float known_face_encodings[][ENCODING_SIZE], char known_face_names[][50]) {
    for (int i = 0; i < ENCODING_SIZE; i++) {
        known_face_encodings[0][i] = 0.10f;   // Simulasi 128 angka ciri wajah "Yana"
    }
    strcpy(known_face_names[0], "Yana");      // Nama untuk tiap wajah (urutan sama dengan encoding)

    int known_face_count = 1;                 // Jumlah wajah yang dikenal
    return known_face_count;                  // Kembalikan jumlah wajah yang dimuat
}

/* ---- face_distance ----
   Menghitung jarak (Euclidean distance) antara dua encoding wajah,
   analog face_recognition.face_distance() di Python. */
float face_distance(float encoding_a[ENCODING_SIZE], float encoding_b[ENCODING_SIZE]) {
    float sum = 0.0f;
    for (int i = 0; i < ENCODING_SIZE; i++) {
        float diff = encoding_a[i] - encoding_b[i];
        sum += diff * diff;
    }
    return sqrtf(sum);
}

/* ---- recognize_faces ----
   Mendeteksi wajah pada frame dan mencocokkannya dengan wajah yang dikenal.
   Deteksi wajah dari kamera disimulasikan (selalu 1 wajah per frame),
   karena C tidak punya OpenCV/VideoCapture bawaan. */
int recognize_faces(float known_face_encodings[][ENCODING_SIZE], char known_face_names[][50],
                     int known_face_count, FaceResult face_results[]) {
    int detected_count = 1;                   // Simulasi: satu wajah terdeteksi tiap frame
    float detected_encoding[ENCODING_SIZE];
    for (int i = 0; i < ENCODING_SIZE; i++) {
        detected_encoding[i] = 0.15f;          // Simulasi encoding wajah yang terdeteksi
    }

    for (int f = 0; f < detected_count; f++) {              // Ulangi untuk setiap wajah
        strcpy(face_results[f].name, "Unknown");             // Nama bawaan jika tidak dikenali

        float best_distance = 1e9f;
        int best_match_index = -1;
        for (int k = 0; k < known_face_count; k++) {         // Hitung perbedaan dengan tiap wajah dikenal
            float d = face_distance(known_face_encodings[k], detected_encoding);
            if (d < best_distance) {                         // Cari indeks wajah paling mirip (analog np.argmin())
                best_distance = d;
                best_match_index = k;
            }
        }

        if (best_match_index != -1 && best_distance <= THRESHOLD) {     // Jika cukup mirip...
            strcpy(face_results[f].name, known_face_names[best_match_index]);  // ...pakai namanya
        }

        // Posisi wajah disimulasikan (pada versi Python didapat dari face_recognition.face_locations())
        face_results[f].top = 50;
        face_results[f].right = 150;
        face_results[f].bottom = 150;
        face_results[f].left = 50;
    }

    return detected_count;   // Kembalikan jumlah wajah yang terdeteksi
}

/* ---- draw_faces ----
   Menggambar kotak dan nama di sekitar wajah.
   Karena C tidak punya jendela video bawaan, hasil digambarkan sebagai teks di konsol. */
void draw_faces(FaceResult face_results[], int face_count) {
    for (int i = 0; i < face_count; i++) {
        printf("Kotak merah: (%d,%d) - (%d,%d) | Label: %s\n",
               face_results[i].left, face_results[i].top,
               face_results[i].right, face_results[i].bottom,
               face_results[i].name);
    }
}

/* ---- main ----
   Fungsi utama: menjalankan "kamera" (disimulasikan) dan mengatur alur program,
   mengikuti struktur while/for/if pada versi Python. */
int main() {
    float known_face_encodings[MAX_KNOWN_FACES][ENCODING_SIZE];
    char known_face_names[MAX_KNOWN_FACES][50];
    int known_face_count = load_known_faces(known_face_encodings, known_face_names);  // Muat wajah dikenal

    FaceResult face_results[MAX_DETECTED_FACES];
    int face_count = 0;
    int process_this_frame = 1;   // Penanda agar hanya separuh frame diproses (1 = True, 0 = False)
    char key;

    while (1) {                                   // Loop sampai tombol 'q' ditekan
        // Pada versi Python: ret, frame = video_capture.read()
        // Di sini pembacaan frame disimulasikan selalu berhasil.

        if (process_this_frame) {                 // Hanya proses frame yang ditandai true
            face_count = recognize_faces(known_face_encodings, known_face_names, known_face_count, face_results);
        }

        process_this_frame = !process_this_frame;  // Bergantian 1/0 (True/False)

        draw_faces(face_results, face_count);      // Gambar kotak dan nama (disimulasikan di konsol)

        printf("Tekan 'q' lalu Enter untuk keluar, atau Enter saja untuk lanjut: ");
        key = (char) getchar();
        if (key == 'q') {                          // Jika tombol 'q' ditekan...
            break;                                 // ...keluar dari loop
        }
        while (getchar() != '\n');                 // Bersihkan sisa buffer input (karakter + Enter)
    }

    printf("Kamera dimatikan. Semua jendela ditutup.\n");   // Analog video_capture.release() & cv2.destroyAllWindows()
    return 0;
}
