import os                 # Untuk membangun path absolut ke file foto
import face_recognition   # Library untuk mendeteksi dan mengenali wajah
import cv2                # OpenCV: untuk kamera, gambar, dan jendela tampilan
import numpy as np        # Untuk operasi array/angka

BASE_DIR = os.path.dirname(os.path.abspath(__file__))   # Folder tempat main.py berada


def load_known_faces():
    """Memuat foto referensi dan mengembalikan daftar encoding serta nama."""
    image_path = os.path.join(BASE_DIR, "yana.jpg")              # Path absolut ke foto referensi
    image = face_recognition.load_image_file(image_path)          # Membaca foto referensi
    face_encoding = face_recognition.face_encodings(image)[0]    # Ubah wajah jadi 128 angka ciri khas

    known_face_encodings = [face_encoding]   # Daftar encoding wajah yang dikenal
    known_face_names = ["Yana"]                   # Nama untuk tiap wajah (urutan sama)
    return known_face_encodings, known_face_names  # Kembalikan keduanya


def recognize_faces(frame, known_face_encodings, known_face_names):
    """Mendeteksi wajah di frame dan mengembalikan posisi serta namanya."""
    small_frame = cv2.resize(frame, (0, 0), fx=0.25, fy=0.25)          # Perkecil gambar jadi 1/4 supaya cepat
    rgb_small_frame = np.ascontiguousarray(small_frame[:, :, ::-1])    # Ubah BGR (OpenCV) ke RGB (face_recognition)
    face_locations = face_recognition.face_locations(rgb_small_frame)  # Cari posisi semua wajah
    face_encodings = face_recognition.face_encodings(rgb_small_frame, face_locations)  # Ubah tiap wajah jadi encoding

    face_names = []                                  # Daftar nama untuk frame ini
    for face_encoding in face_encodings:             # Ulangi untuk setiap wajah
        name = "Unknown"                             # Nama bawaan jika tidak dikenali
        face_distances = face_recognition.face_distance(known_face_encodings, face_encoding)  # Hitung perbedaan dengan wajah dikenal
        best_match_index = np.argmin(face_distances) # Indeks wajah paling mirip
        if face_distances[best_match_index] <= 0.6:  # Jika cukup mirip...
            name = known_face_names[best_match_index]  # ...pakai namanya
        face_names.append(name)                      # Simpan nama

    return face_locations, face_names                # Kembalikan posisi dan nama


def draw_faces(frame, face_locations, face_names):
    """Menggambar kotak dan nama di sekitar wajah pada frame."""
    for (top, right, bottom, left), name in zip(face_locations, face_names):  # Untuk tiap wajah beserta namanya
        top *= 4      # Kalikan 4 karena gambar tadi diperkecil jadi 1/4
        right *= 4
        bottom *= 4
        left *= 4
        cv2.rectangle(frame, (left, top), (right, bottom), (0, 0, 255), 2)   # Kotak merah di sekeliling wajah
        cv2.rectangle(frame, (left, bottom - 35), (right, bottom), (0, 0, 255), cv2.FILLED)  # Kotak merah penuh untuk label
        cv2.putText(frame, name, (left + 6, bottom - 6), cv2.FONT_HERSHEY_DUPLEX, 1.0, (255, 255, 255), 1)  # Tulis nama warna putih


def main():
    """Fungsi utama: menjalankan kamera dan pengenalan wajah."""
    known_face_encodings, known_face_names = load_known_faces()   # Muat wajah yang dikenal

    video_capture = cv2.VideoCapture(0)   # Buka webcam (0 = kamera bawaan)

    face_locations = []         # Posisi wajah terakhir
    face_names = []             # Nama wajah terakhir
    process_this_frame = True   # Penanda agar hanya setengah frame yang diproses

    while True:                                  # Loop sampai tombol 'q' ditekan
        ret, frame = video_capture.read()        # Ambil 1 gambar dari kamera
        if not ret:                              # Jika gagal...
            break                                # ...keluar dari loop

        if process_this_frame:                   # Hanya proses frame yang ditandai True
            face_locations, face_names = recognize_faces(frame, known_face_encodings, known_face_names)  # Kenali wajah

        process_this_frame = not process_this_frame   # Bergantian True/False

        draw_faces(frame, face_locations, face_names)  # Gambar kotak dan nama

        cv2.imshow('Video', frame)               # Tampilkan hasil di jendela 'Video'

        if cv2.waitKey(1) & 0xFF == ord('q'):    # Jika tombol 'q' ditekan...
            break                                # ...keluar dari loop

    video_capture.release()    # Matikan kamera
    cv2.destroyAllWindows()    # Tutup semua jendela


if __name__ == "__main__":   # Hanya dijalankan jika file ini dijalankan langsung (bukan di-import)
    main()                   # Panggil fungsi utama