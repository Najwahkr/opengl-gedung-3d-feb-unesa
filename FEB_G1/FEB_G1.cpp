#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

// ===================== VARIABEL KAMERA & SKALA =====================
float camRadius = 220.0f;
float camRotX = 15.0f;
float camRotY = -25.0f;
float skalaAll = 1.0f;

// ===================== VARIABEL CAHAYA =====================
float lightX = 80.0f;
float lightY = 80.0f;

// ===================== KONSTANTA GEDUNG =====================

const float GEDUNG_W = 205.5f;
const float GEDUNG_H = 30.0f;
const float GEDUNG_D = 40.0f;

// ===================== STRUKTUR FASADE DEPAN =====================
// Untuk menyimpan posisi panel depan agar tidak dihitung berulang-ulang
struct FacadePanel {
    float x[15];    // pakai indeks 1..14
    float zFront;   // posisi z fasade depan
};

// global
FacadePanel facade;

// -------------------------------------------------------------------
// FUNGSI BANTU: BALOK / KOTAK DENGAN WARNA SENDIRI
// -------------------------------------------------------------------
void drawBox(float tx, float ty, float tz,
    float sx, float sy, float sz,
    float r, float g, float b)
{
    glPushMatrix();
    glTranslatef(tx, ty, tz);
    glScalef(sx, sy, sz);
    glColor3f(r, g, b);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// -------------------------------------------------------------------
// INISIALISASI POSISI PANEL DEPAN (HANYA SEKALI)
// -------------------------------------------------------------------
void initFacadePanels()
{

    float gapNormal = 15.0f;
    float gapPintu = gapNormal * 1.20f;
    float gapAkhir = gapNormal * 1.30f;

    // panel 1 nempel TEPI kiri balok utama
    facade.x[1] = -GEDUNG_W / 2.0f;

    for (int i = 2; i <= 14; i++)
    {
        if (i == 6 || i == 7)
            facade.x[i] = facade.x[i - 1] + gapPintu;  // pintu
        else if (i == 14)
            facade.x[i] = facade.x[i - 1] + gapAkhir;  // panel kanan (lebih lebar)
        else
            facade.x[i] = facade.x[i - 1] + gapNormal; // normal
    }

    // posisi z depan gedung sama seperti sebelumnya
    facade.zFront = GEDUNG_D / 2.0f + 1.0f;
}

// -------------------------------------------------------------------
// TANAH / JALAN PAVING DI DEPAN GEDUNG
// -------------------------------------------------------------------
void gambarJalan()
{
    // paving lebih panjang (hingga belakang)
    drawBox(
        0.0f,
        -GEDUNG_H / 2.0f - 2.0f,
        0.0f,                 // pusat Z bukan di depan
        GEDUNG_W * 2.0f,
        2.0f,
        GEDUNG_D * 4.0f,      // dibuat lebih panjang
        0.7f, 0.7f, 0.7f
    );
}

// -------------------------------------------------------------------
// BLOK UTAMA GEDUNG (BADAN BIRU KEPUTIHAN)
// -------------------------------------------------------------------
void gambarBlokUtama()
{
    drawBox(
        0.0f, 0.0f, 0.0f,
        GEDUNG_W, GEDUNG_H, GEDUNG_D,
        0.8f, 1.0f, 1.0f      // biru keputihan
    );
}

// -------------------------------------------------------------------
// FASADE DEPAN
// -------------------------------------------------------------------
void gambarDepan()
{
    float z = facade.zFront;   // sama dengan GEDUNG_D/2 + 1

    // ==================== PANEL TEGAK (diperkecil) ====================
    for (int i = 1; i <= 14; i++)
    {
        drawBox(
            facade.x[i], 0.0f, z,
            3.0f, GEDUNG_H + 2.0f, 2.0f,    // lebar 3
            0.3f, 0.6f, 1.0f                // biru panel tegak
        );
    }

    // ==================== PANEL HORIZONTAL ====================
    float mid = (facade.x[1] + facade.x[14]) / 2.0f;
    drawBox(
        mid, 0.0f, z + 0.4f,
        (facade.x[14] - facade.x[1]) + 4.0f, 4.0f, 2.0f,
        0.2f, 0.5f, 1.0f
    );

    // ==================== STRIP 3 BARIS ====================
    float yStrip = -2.0f;
    for (int i = 1; i < 14; i++)
    {
        // Hilangkan strip hanya pada baris 5–6
        if (i == 5 || i == 6) continue;

        float gap = facade.x[i + 1] - facade.x[i];
        float cx = (facade.x[i] + facade.x[i + 1]) / 2.0f;

        for (int r = 0; r < 3; r++)
        {
            drawBox(
                cx, yStrip - r, z + 1.2,
                gap * 0.85f, 0.55f, 1.0f,
                0.7f, 0.9f, 1.0f
            );
        }
    }

    // ==================== JENDELA LANTAI 2 ====================

    float y2 = 9.5f;   // naik sedikit lagi
    float h2 = 3.8f;

    // L2: baris 13 & 14 TANPA jendela => hanya sampai gap ke-11
    for (int i = 1; i <= 11; i++)
    {
        float gap = facade.x[i + 1] - facade.x[i];
        float cx = (facade.x[i] + facade.x[i + 1]) / 2.0f;

        drawBox(
            cx, y2, z + 0.2f,
            gap * 0.35f, h2, 1.0f,
            0.95f, 0.8f, 0.9f    // warna kaca jendela
        );
    }

    // ==================== JENDELA LANTAI 1 ====================
    float y1 = yStrip - 5.0f;   // turun sedikit
    float h1 = 3.6f;

    // L1: baris 14 tanpa jendela => sampai gap ke-12 saja
    for (int i = 1; i <= 12; i++)
    {
        if (i == 5 || i == 6) continue;
        float gap = facade.x[i + 1] - facade.x[i];
        float cx = (facade.x[i] + facade.x[i + 1]) / 2.0f;

        drawBox(
            cx, y1, z + 0.2f,
            gap * 0.35f, h1, 1.0f,
            0.95f, 0.8f, 0.9f    // sama seperti L2
        );
    }

    // ==================== PINTU (5–6 dan 6–7) ====================
    float doorH = 12.0f;
    float yDoor = -GEDUNG_H / 2.0f + doorH / 2.0f;

    // posisi Z
    float zWhite = z + 0.25f;         // panel putih
    float zBlack = z + 0.30f;         // panel hitam (lebih maju 0.05f)
    float zFrame = z + 0.20f;         // bingkai pintu

    // posisi tengah pintu
    float cxL = (facade.x[5] + facade.x[6]) / 2.0f;
    float cxR = (facade.x[6] + facade.x[7]) / 2.0f;

    // lebar pintu
    float wL = (facade.x[6] - facade.x[5]) * 0.70f;
    float wR = (facade.x[7] - facade.x[6]) * 0.70f;

    // ukuran panel hitam & putih
    float hitamL = wL * 0.35f;
    float putihL = wL * 0.06f;

    float hitamR = wR * 0.35f;
    float putihR = wR * 0.06f;

    // ==================== BINGKAI PINTU ====================
    drawBox(cxL, yDoor, zFrame, wL, doorH, 0.25f, 0.9f, 0.8f, 0.95f);
    drawBox(cxR, yDoor, zFrame, wR, doorH, 0.25f, 0.9f, 0.8f, 0.95f);


    // ==================== PINTU KIRI ====================

    // panel hitam kiri
    drawBox(cxL - (putihL + hitamL) / 2.0f, yDoor, zBlack,
        hitamL, doorH * 0.8f, 0.20f,
        0.0f, 0.0f, 0.0f);

    // panel hitam kanan
    drawBox(cxL + (putihL + hitamL) / 2.0f, yDoor, zBlack,
        hitamL, doorH * 0.8f, 0.20f,
        0.0f, 0.0f, 0.0f);

    // panel putih tipis (tengah)
    drawBox(cxL, yDoor, zWhite,
        putihL, doorH * 0.8f, 0.20f,
        1.0f, 1.0f, 1.0f);


    // ==================== PINTU KANAN ====================

    // panel hitam kiri
    drawBox(cxR - (putihR + hitamR) / 2.0f, yDoor, zBlack,
        hitamR, doorH * 0.8f, 0.20f,
        0.0f, 0.0f, 0.0f);

    // panel hitam kanan
    drawBox(cxR + (putihR + hitamR) / 2.0f, yDoor, zBlack,
        hitamR, doorH * 0.8f, 0.20f,
        0.0f, 0.0f, 0.0f);

    // panel putih tipis (tengah)
    drawBox(cxR, yDoor, zWhite,
        putihR, doorH * 0.8f, 0.20f,
        1.0f, 1.0f, 1.0f);

}

// -------------------------------------------------------------------
// KANOPI DEPAN (PAKAI DATA PANEL GLOBAL)
// -------------------------------------------------------------------
void gambarKanopi()
{
    float zDepan = facade.zFront;
    float zKanopi = zDepan + 7.5f;  // maju ke depan
    float yKanopi = 1.5f;           // tinggi sejajar panel horizontal

    // kiri & kanan mengikuti panel 5 sampai 7
    float xKiriKanopi = facade.x[5];
    float xKananKanopi = facade.x[7];

    // lebar kiri-kanan
    float kanopiW = (xKananKanopi - xKiriKanopi) + 22.0f;

    // titik tengah
    float centerKanopi = (xKiriKanopi + xKananKanopi) / 2.0f;

    // ======== KANOPI PUTIH ========
    drawBox(centerKanopi, yKanopi, zKanopi,
        kanopiW, 3.0f, 30.0f,
        1.0f, 1.0f, 1.0f);

    // ======== GARIS BIRU ========
    drawBox(centerKanopi, yKanopi - 2.0f, zKanopi + 0.7f,
        kanopiW, 1.5f, 27.0f,
        0.2f, 0.45f, 1.0f);

    // ======== TIANG KANOPI ========
    float tiangH = 20.0f;
    float tiangW = 2.0f;

    // tiang turun sampai paving
    float yTiang = yKanopi - (tiangH / 2.0f) - 2.0f;

    // posisinya harus tepat di bawah depan kanopi
    float zTiang = zKanopi + 15.0f - 1.0f;

    // tiang sejajar panel 5, 6, 7
    drawBox(facade.x[5], yTiang, zTiang, tiangW, tiangH, 2.2f,
        0.2f, 0.45f, 1.0f);
    drawBox(facade.x[6], yTiang, zTiang, tiangW, tiangH, 2.2f,
        0.2f, 0.45f, 1.0f);
    drawBox(facade.x[7], yTiang, zTiang, tiangW, tiangH, 2.2f,
        0.2f, 0.45f, 1.0f);
}

// -------------------------------------------------------------------
// FASADE BELAKANG (mirip depan, cukup rotate 180 derajat)
// -------------------------------------------------------------------
void gambarBelakang()
{
    glPushMatrix();
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
    gambarDepan();
    glPopMatrix();
}

// -------------------------------------------------------------------
// TAMPILAN SAMPING KIRI & KANAN
// -------------------------------------------------------------------
void gambarSamping()
{
    float xKiri = -GEDUNG_W / 2.0f;
    float xKanan = GEDUNG_W / 2.0f;

    float panelBigW = 4.0f;        // panel pojok
    float panelSmallW = 1.3f;        // panel kecil
    float panelH = GEDUNG_H + 2.0f;


    float kacaH = 2.5f;
    float kacaOut = 0.2f;      // seberapa jauh kaca menonjol keluar
    float yKaca = -5.0f;

    // posisi Z sepanjang samping
    float zBack = -GEDUNG_D / 2.0f + 2.0f;
    float zFront = GEDUNG_D / 2.0f - 2.0f;
    float midZ = (zBack + zFront) / 2.0f;

    float offset = 2.8f;
    float zPanel1 = midZ - offset;
    float zPanel2 = midZ + offset;

    // kaca memanjang dari panel pojok ke panel kecil
    float zKaca1a = zBack;
    float zKaca1b = zPanel1;

    float zKaca2a = zPanel2;
    float zKaca2b = zFront;

    float yHoriz = 0.0f;

    // =====================================================================
    //                      PANEL POJOK KIRI (DEPAN + BELAKANG)
    // =====================================================================
    drawBox(xKiri, 0.0f, zBack,
        panelBigW, panelH, 3.0f,
        0.30f, 0.60f, 1.0f);
    drawBox(xKiri, 0.0f, zFront,
        panelBigW, panelH, 3.0f,
        0.30f, 0.60f, 1.0f);

    // =====================================================================
    //                 KACA KIRI – MENGHADAP LUAR (AXIS X)
    // =====================================================================
    auto kacaKeluar = [&](float zA, float zB, float xSide)
        {
            float centerZ = (zA + zB) / 2.0f;
            float width = fabsf(zB - zA) * 0.65f;

            float xPos = xSide + ((xSide < 0.0f) ? -kacaOut : +kacaOut);

            drawBox(
                xPos, yKaca, centerZ,
                0.8f, kacaH, width,         // tipis karena menghadap X
                0.95f, 0.80f, 0.90f         // warna kaca samping
            );
        };

    // kaca kiri belakang – panel kecil 1
    kacaKeluar(zKaca1a, zKaca1b, xKiri);

    // kaca kiri depan – panel kecil 2
    kacaKeluar(zKaca2a, zKaca2b, xKiri);

    // =====================================================================
    //                        PANEL KECIL KIRI
    // =====================================================================
    drawBox(xKiri, 0.0f, zPanel1,
        panelSmallW, panelH, 2.0f,
        0.25f, 0.55f, 1.0f);
    drawBox(xKiri, 0.0f, zPanel2,
        panelSmallW, panelH, 2.0f,
        0.25f, 0.55f, 1.0f);

    // =====================================================================
    //                   SAMPING KANAN 
    // =====================================================================
    // panel pojok kanan
    drawBox(xKanan, 0.0f, zBack,
        panelBigW, panelH, 3.0f,
        0.30f, 0.60f, 1.0f);
    drawBox(xKanan, 0.0f, zFront,
        panelBigW, panelH, 3.0f,
        0.30f, 0.60f, 1.0f);

    // kaca menghadap luar kanan
    kacaKeluar(zKaca1a, zKaca1b, xKanan);
    kacaKeluar(zKaca2a, zKaca2b, xKanan);

    // panel kecil kanan
    drawBox(xKanan, 0.0f, zPanel1,
        panelSmallW, panelH, 2.0f,
        0.25f, 0.55f, 1.0f);
    drawBox(xKanan, 0.0f, zPanel2,
        panelSmallW, panelH, 2.0f,
        0.25f, 0.55f, 1.0f);

    // =====================================================================
    //            PANEL HORIZONTAL 
    // =====================================================================
    drawBox(xKiri, yHoriz, midZ,
        3.5f, 4.0f, GEDUNG_D - 4.0f,
        0.20f, 0.50f, 1.0f);
    drawBox(xKanan, yHoriz, midZ,
        3.5f, 4.0f, GEDUNG_D - 4.0f,
        0.20f, 0.50f, 1.0f);
}

// -------------------------------------------------------------------
// ATAP GEDUNG
// -------------------------------------------------------------------
void gambarAtap()
{
    glColor3f(0.8f, 0.35f, 0.1f);   // warna coklat atap

    float xL = -GEDUNG_W / 2.0f;   // kiri gedung
    float xR = GEDUNG_W / 2.0f;   // kanan gedung

    float zF = GEDUNG_D / 2.0f;   // depan gedung
    float zB = -GEDUNG_D / 2.0f;   // belakang gedung

    float yTop = GEDUNG_H / 2.0f + 18.0f;   // puncak atap
    float yEdge = GEDUNG_H / 2.0f + 1.0f;    // pinggir atap

    float midX = 0.0f;   // titik tengah X

    // ================================
    // 1. SEGITIGA KIRI
    // ================================
    glBegin(GL_TRIANGLES);
    glVertex3f(xL, yEdge, zF);   // depan kiri
    glVertex3f(xL, yEdge, zB);   // belakang kiri
    glVertex3f(midX, yTop, 0.0f); // titik puncak
    glEnd();

    // ================================
    // 2. SEGITIGA KANAN
    // ================================
    glBegin(GL_TRIANGLES);
    glVertex3f(xR, yEdge, zF);   // depan kanan
    glVertex3f(xR, yEdge, zB);   // belakang kanan
    glVertex3f(midX, yTop, 0.0f); // titik puncak
    glEnd();

    // ================================
    // 3. JAJARGENJANG DEPAN
    // ================================
    glBegin(GL_QUADS);
    glVertex3f(xL, yEdge, zF);   // kiri bawah depan
    glVertex3f(xR, yEdge, zF);   // kanan bawah depan
    glVertex3f(midX, yTop, 0.0f); // puncak
    glVertex3f(midX, yTop, 0.0f); // puncak sama (dua titik)
    glEnd();

    // ================================
    // 4. JAJARGENJANG BELAKANG
    // ================================
    glBegin(GL_QUADS);
    glVertex3f(xL, yEdge, zB);   // kiri bawah belakang
    glVertex3f(xR, yEdge, zB);   // kanan bawah belakang
    glVertex3f(midX, yTop, 0.0f); // puncak
    glVertex3f(midX, yTop, 0.0f); // puncak sama
    glEnd();
}

// -------------------------------------------------------------------
// GAMBAR SELURUH GEDUNG
// -------------------------------------------------------------------
void gambarGedung()
{
    gambarBlokUtama();
    gambarDepan();
    gambarBelakang();
    gambarSamping();
    gambarAtap();
    gambarJalan();
    gambarKanopi();
}

// -------------------------------------------------------------------
// RENDER SCENE
// -------------------------------------------------------------------
void renderScene()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // kamera
    glTranslatef(0.0f, 0.0f, -camRadius);
    glRotatef(camRotX, 1.0f, 0.0f, 0.0f);
    glRotatef(camRotY, 0.0f, 1.0f, 0.0f);
    glScalef(skalaAll, skalaAll, skalaAll);

    // posisi cahaya
    GLfloat pos[] = { lightX, lightY, 80.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    glEnable(GL_COLOR_MATERIAL);
    gambarGedung();
    glDisable(GL_COLOR_MATERIAL);

    glutSwapBuffers();
}

// -------------------------------------------------------------------
// RESHAPE
// -------------------------------------------------------------------
void reshape(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / (float)h, 1.0, 1000.0);

    glMatrixMode(GL_MODELVIEW);
}

// -------------------------------------------------------------------
// KEYBOARD: W/S/A/D ROTATE, F/G SCALE
// -------------------------------------------------------------------
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        camRotX -= 3.0f; break;
    case 's':
    case 'S':
        camRotX += 3.0f; break;
    case 'a':
    case 'A':
        camRotY -= 3.0f; break;
    case 'd':
    case 'D':
        camRotY += 3.0f; break;

    case 'f':
    case 'F':
        skalaAll -= 0.05f;
        if (skalaAll < 0.3f) skalaAll = 0.3f;
        break;
    case 'g':
    case 'G':
        skalaAll += 0.05f;
        break;

    case 27: // ESC
        exit(0);
    }
    glutPostRedisplay();
}

// -------------------------------------------------------------------
// SPECIAL KEYS: UP / DOWN UNTUK ZOOM (radius kamera)
// -------------------------------------------------------------------
void specialKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_UP)   camRadius -= 5.0f;
    if (key == GLUT_KEY_DOWN) camRadius += 5.0f;

    if (camRadius < 90.0f)  camRadius = 90.0f;
    if (camRadius > 400.0f) camRadius = 400.0f;

    glutPostRedisplay();
}

// -------------------------------------------------------------------
// MOUSE: KLIK KANAN = PERBESAR
// -------------------------------------------------------------------
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
    {
        skalaAll += 0.1f;
        glutPostRedisplay();
    }
}

// -------------------------------------------------------------------
// MOUSE PASSIVE: GERAKKAN CAHAYA
// -------------------------------------------------------------------
void passiveMouse(int x, int y)
{
    lightX = (x - 400) / 4.0f;
    lightY = (300 - y) / 4.0f;
    glutPostRedisplay();
}

// -------------------------------------------------------------------
// INIT OPENGL (LIGHTING + SHADING)
// -------------------------------------------------------------------
void init()
{
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);                    // shading halus
    glClearColor(0.75f, 0.85f, 1.0f, 1.0f);     // langit biru muda

    GLfloat amb[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat diff[] = { 1.0f, 1.0f, 0.95f, 1.0f };
    GLfloat spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glMaterialf(GL_FRONT, GL_SHININESS, 80.0f);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // inisialisasi posisi panel fasade (sekali di awal)
    initFacadePanels();
}

// -------------------------------------------------------------------
// MAIN
// -------------------------------------------------------------------
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gedung Biru 3D - GLUT (Refactor Box)");

    init();
    glutReshapeFunc(reshape);
    glutDisplayFunc(renderScene);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutPassiveMotionFunc(passiveMouse);

    glutMainLoop();
    return 0;
}
