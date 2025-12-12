#include <windows.h> 
#include <GL/glut.h>
#include <GL/glu.h> 
#include <math.h>

// --- WARNA ---
#define COLOR_CREAM 245, 235, 200
#define COLOR_TOSCA 0, 160, 160
#define COLOR_RED_ROOF 180, 60, 40
#define COLOR_WHITE 255, 255, 255
#define COLOR_GLASS_DARK 30, 30, 50 
#define COLOR_FRAME_BROWN 80, 40, 10 
#define COLOR_GREY 120, 120, 120
#define COLOR_METAL 192, 192, 192 
#define COLOR_GRASS 34, 139, 34 
#define COLOR_ASPHALT 60, 60, 60 
#define COLOR_PAVING 180, 180, 180 


// --- VARIABEL KAMERA ---
float angleX = 15.0f;
float angleY = -20.0f;
float zoom = -35.0f;

// --- FUNGSI UTILITY ---
void setColor(int r, int g, int b, float alpha = 1.0f) {
    glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, alpha);
}
void setMaterial(int r, int g, int b, float shininess = 10.0f) {
    float color[] = { r / 255.0f, g / 255.0f, b / 255.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, color);
    glMaterialfv(GL_FRONT, GL_SPECULAR, color);
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);
}
void drawCube(float w, float h, float d) {
    glPushMatrix();
    glScalef(w, h, d);
    glutSolidCube(1.0f);
    glPopMatrix();
}
void drawCylinder(float radius, float height) {
    GLUquadricObj* quadratic = gluNewQuadric();
    gluQuadricNormals(quadratic, GLU_SMOOTH);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadratic, radius, radius, height, 32, 1);
    gluDeleteQuadric(quadratic);
    glPopMatrix();
}
void drawPottedPlant(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    setMaterial(150, 80, 50, 5.0f); setColor(150, 80, 50);
    glPushMatrix(); glTranslatef(0.0f, 0.3f, 0.0f); drawCylinder(0.4f, 0.6f); glPopMatrix();
    setMaterial(COLOR_GRASS, 50.0f); setColor(COLOR_GRASS);
    glTranslatef(0.0f, 0.6f, 0.0f); glutSolidSphere(0.8f, 16, 16);
    glPopMatrix();
}
void drawLimasan(float w, float d, float h) {
    float topW = w * 0.65f; float topD = d * 0.4f;
    setMaterial(COLOR_RED_ROOF, 10.0f); setColor(COLOR_RED_ROOF);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.5f, 1.0f); glVertex3f(-w / 2, 0, d / 2); glVertex3f(w / 2, 0, d / 2); glVertex3f(topW / 2, h, 0); glVertex3f(-topW / 2, h, 0);
    glNormal3f(0.0f, 0.5f, -1.0f); glVertex3f(-w / 2, 0, -d / 2); glVertex3f(w / 2, 0, -d / 2); glVertex3f(topW / 2, h, 0); glVertex3f(-topW / 2, h, 0);
    glNormal3f(-1.0f, 0.5f, 0.0f); glVertex3f(-w / 2, 0, d / 2); glVertex3f(-w / 2, 0, -d / 2); glVertex3f(-topW / 2, h, 0); glVertex3f(-topW / 2, h, 0);
    glNormal3f(1.0f, 0.5f, 0.0f); glVertex3f(w / 2, 0, d / 2); glVertex3f(w / 2, 0, -d / 2); glVertex3f(topW / 2, h, 0); glVertex3f(topW / 2, h, 0);
    glEnd();
    setMaterial(150, 40, 20, 5.0f); setColor(150, 40, 20);
    glPushMatrix();
    glTranslatef(0.0f, h - 0.05f, 0.0f);
    drawCube(topW + 0.5f, 0.1f, topD);
    glPopMatrix();
}
void drawDetailedWindow(float x, float y, float z, float w, float h) {
    glPushMatrix();
    glTranslatef(x, y, z);
    setMaterial(30, 30, 50, 90.0f); setColor(30, 30, 50);
    drawCube(w, h, 0.2f);
    setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.05f);
    drawCube(w + 0.3f, 0.15f, 0.3f);
    glTranslatef(0.0f, -h, 0.0f);
    drawCube(w + 0.3f, 0.15f, 0.3f);
    glTranslatef(-w / 2, h / 2, 0.0f);
    drawCube(0.15f, h + 0.3f, 0.3f);
    glTranslatef(w, 0.0f, 0.0f);
    drawCube(0.15f, h + 0.3f, 0.3f);
    setMaterial(180, 180, 180, 10.0f); setColor(180, 180, 180);
    glTranslatef(-w / 2, 0.0f, 0.0f);
    drawCube(0.1f, h, 0.3f);
    glPopMatrix();
    glPopMatrix();
}
void drawSideWindow(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    setMaterial(30, 30, 50, 90.0f); setColor(30, 30, 50);
    drawCube(w, h, d);
    setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
    drawCube(w + 0.2f, 0.1f, d + 0.2f);
    glTranslatef(0.0f, -h, 0.0f);
    drawCube(w + 0.2f, 0.1f, d + 0.2f);
    float separation = w / 4.0f;
    for (int i = -1; i <= 1; i++) {
        glPushMatrix();
        glTranslatef(i * separation, h / 2.0f, 0.0f);
        drawCube(0.1f, h, d + 0.1f);
        glPopMatrix();
    }
    glPopMatrix();
}
void drawMainGlassDoor(float x, float y, float z, float w, float h) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // 1. Kaca Gelap (Dasar)
    setMaterial(COLOR_GLASS_DARK, 90.0f); setColor(COLOR_GLASS_DARK, 0.7f);
    drawCube(w, h, 0.1f);

    // 2. Frame Coklat Tipis
    setMaterial(COLOR_FRAME_BROWN, 5.0f); setColor(COLOR_FRAME_BROWN);
    float frameThickness = 0.15f;
    float frameDepth = 0.15f;

    // Frame Atas, Bawah, Kiri, Kanan
    glPushMatrix(); glTranslatef(0.0f, h / 2.0f, 0.0f); drawCube(w + frameThickness * 2, frameThickness, frameDepth); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, -h / 2.0f, 0.0f); drawCube(w + frameThickness * 2, frameThickness, frameDepth); glPopMatrix();
    glPushMatrix(); glTranslatef(-w / 2.0f - frameThickness / 2.0f, 0.0f, 0.0f); drawCube(frameThickness, h, frameDepth); glPopMatrix();
    glPushMatrix(); glTranslatef(w / 2.0f + frameThickness / 2.0f, 0.0f, 0.0f); drawCube(frameThickness, h, frameDepth); glPopMatrix();

    // 3. Garis Pemisah Tengah (Frame Coklat Vertikal)
    setMaterial(COLOR_FRAME_BROWN, 5.0f); setColor(COLOR_FRAME_BROWN);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    drawCube(frameThickness, h, frameDepth);
    glPopMatrix();

    // 4. Gagang Pintu (Vertikal, Perak - Dikoreksi)
    setMaterial(COLOR_METAL, 80.0f); setColor(COLOR_METAL);

    float handleOffset = w / 4.0f;
    float handleDepth = 0.05f;

    // Gagang Kiri 
    glPushMatrix();
    glTranslatef(-handleOffset, 0.0f, handleDepth);
    drawCube(0.08f, h * 0.7f, 0.08f);
    glPopMatrix();

    // Gagang Kanan 
    glPushMatrix();
    glTranslatef(handleOffset, 0.0f, handleDepth);
    drawCube(0.08f, h * 0.7f, 0.08f);
    glPopMatrix();

    glPopMatrix();
}
void drawCar(float colorR, float colorG, float colorB) {
    float bodyW = 2.0f; float bodyH = 0.8f; float bodyD = 4.0f;
    float cabW = 1.8f; float cabH = 0.6f; float cabD = 2.0f;
    float cabY = bodyH / 2.0f + cabH / 2.0f;

    // 1. Body Bawah
    setMaterial(colorR, colorG, colorB, 50.0f); setColor(colorR, colorG, colorB);
    drawCube(bodyW, bodyH, bodyD);

    // 2. Kabin Atas (Jendela)
    setMaterial(0, 0, 0, 90.0f); setColor(0, 0, 0, 0.8f);
    glPushMatrix();
    glTranslatef(0.0f, cabY, 0.0f);
    drawCube(cabW, cabH, cabD);
    glPopMatrix();

    // 3. Roda (Hitam)
    setMaterial(20, 20, 20, 5.0f); setColor(20, 20, 20);
    float wheelR = 0.3f;
    float wheelX[] = { -bodyW / 2.0f - 0.1f, bodyW / 2.0f + 0.1f };
    float wheelZ[] = { bodyD / 4.0f, -bodyD / 4.0f };
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            glPushMatrix();
            glTranslatef(wheelX[i], -bodyH / 2.0f, wheelZ[j]);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
            drawCylinder(wheelR, 0.3f);
            glPopMatrix();
        }
    }
}
void drawGround() {
    float size = 40.0f; float step = 2.0f;
    setMaterial(COLOR_GREY, 5.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (float i = -size; i < size; i += step) {
        for (float j = -size; j < size; j += step) {
            if (((int)i + (int)j) % 4 == 0) setColor(130, 130, 130);
            else setColor(COLOR_GREY);
            glVertex3f(i, -0.1f, j);
            glVertex3f(i + step, -0.1f, j);
            glVertex3f(i + step, -0.1f, j + step);
            glVertex3f(i, -0.1f, j + step);
        }
    }
    glEnd();
}

// --- GEDUNG UTUH ---
void drawBuilding() {

    // --- VARIABEL UTAMA KETINGGIAN & POSISI ---
    float buildingZ = -5.0f;
    float terasZ = 3.0f;

    float wallHeight = 7.0f;
    float wallTopY = wallHeight / 2.0f;
    float wallMaxY = wallHeight;

    float terasBaseHeight = 1.0f;
    float terasBaseY = terasBaseHeight / 2.0f;
    float pilarHeight = 6.0f;
    float lisToscaHeight = 1.5f;
    float pilarTopY = terasBaseHeight + pilarHeight + (lisToscaHeight / 2.0f);

    float wallWidth = 22.0f;
    float sideBlockWidth = 6.0f;
    float facadeZ = buildingZ + 5.0f;

    drawGround();

    // 6. AREA PAVING DEPAN DAN LANDSCAPE (KOREKSI TERAKHIR)

    // PAVING BLOCK DEPAN (mengganti rumput ngarep - Z=6.0)
    setMaterial(COLOR_PAVING, 10.0f); setColor(COLOR_PAVING);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 6.0f);
    drawCube(32.0f, 0.1f, 6.0f); // Dari teras (Z=3) sampai jalan (Z=9)
    glPopMatrix();

    // JALAN ASPAL DAN GARIS JALAN (Z=13.0)
    setMaterial(COLOR_ASPHALT, 5.0f); setColor(COLOR_ASPHALT);
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 13.0f);
    drawCube(40.0f, 0.1f, 8.0f);
    glPopMatrix();
    // Garis Kuning Jalan
    setMaterial(255, 255, 0, 10.0f); setColor(255, 255, 0);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 9.0f);
    drawCube(40.0f, 0.01f, 0.1f);
    glPopMatrix();


    // 1. DINDING UTAMA (Cream) - BLOK TENGAH
    setMaterial(COLOR_CREAM, 10.0f); setColor(COLOR_CREAM);
    glPushMatrix();
    glTranslatef(0.0f, wallTopY, buildingZ);
    drawCube(wallWidth, wallHeight, 10.0f);
    glPopMatrix();

    // 2. DINDING BELAKANG (Cream) 
    setMaterial(COLOR_CREAM, 10.0f); setColor(COLOR_CREAM);
    glPushMatrix();
    glTranslatef(0.0f, wallTopY, buildingZ - 5.0f);
    drawCube(wallWidth + 2 * sideBlockWidth, wallHeight, 1.0f);
    glPopMatrix();

    // 3. BAGIAN TOSCA (Samping) - BLOK BESAR
    setMaterial(COLOR_TOSCA, 15.0f); setColor(COLOR_TOSCA);
    float centerToSide = wallWidth / 2.0f + sideBlockWidth / 2.0f - 0.05f;

    glPushMatrix(); // Blok Samping Kiri (Tosca)
    glTranslatef(-centerToSide, wallTopY, buildingZ);
    drawCube(sideBlockWidth, wallHeight, 10.0f);
    glPopMatrix();

    glPushMatrix(); // Blok Samping Kanan (Tosca)
    glTranslatef(centerToSide, wallTopY, buildingZ);
    drawCube(sideBlockWidth, wallHeight, 10.0f);
    glPopMatrix();

    // DETAIL JENDELA SAMPING TOSCA
    float windowY = wallMaxY - 1.5f;
    float windowW = 4.0f; float windowH = 1.5f;
    float sideWindowZ = facadeZ + 0.05f;

    drawSideWindow(-(wallWidth / 2.0f + sideBlockWidth - 1.0f), windowY, sideWindowZ, windowW, windowH, 0.05f);
    drawSideWindow((wallWidth / 2.0f + sideBlockWidth - 1.0f), windowY, sideWindowZ, windowW, windowH, 0.05f);


    // 4. TERAS DEPAN (Dasar dan Pilar)

    // BASE TERAS (PUTIH - Kaki Gedung)
    setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
    glPushMatrix();
    glTranslatef(0.0f, terasBaseY, terasZ);
    drawCube(32.0f, terasBaseHeight, 3.0f);
    glPopMatrix();

    // PILAR BULAT (4 Pilar)
    setMaterial(COLOR_TOSCA, 15.0f); setColor(COLOR_TOSCA);
    float pilarX[] = { -12.0f, -4.0f, 4.0f, 12.0f };
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(pilarX[i], terasBaseHeight, terasZ);
        drawCylinder(0.8f, pilarHeight);
        glPopMatrix();

        // Umpak Bawah Putih
        setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
        glPushMatrix();
        glTranslatef(pilarX[i], terasBaseHeight + 0.4f, terasZ);
        drawCube(2.0f, 0.8f, 2.0f);
        glPopMatrix();
    }

    // Lis Tosca Besar (Balok Atas Teras)
    setMaterial(COLOR_TOSCA, 15.0f); setColor(COLOR_TOSCA);
    glPushMatrix();
    glTranslatef(0.0f, pilarTopY, terasZ);
    drawCube(32.0f, lisToscaHeight, 3.0f);
    glPopMatrix();

    // Lis Putih di bawah Lis Tosca
    float lisPutihY = pilarTopY - 1.0f;
    setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
    glPushMatrix();
    glTranslatef(0.0f, lisPutihY, terasZ);
    drawCube(32.0f, 0.5f, 3.0f);
    glPopMatrix();

    // LIS PROFIL PUTIH BERULANG
    float profilZ = terasZ + 1.5f + 0.05f;
    for (float k = -15.0f; k <= 15.0f; k += 2.0f) {
        glPushMatrix();
        glTranslatef(k, lisPutihY, profilZ);
        drawCube(1.0f, 0.8f, 0.2f);
        glPopMatrix();
    }
    // Papan Nama (Hitam)
    setMaterial(20, 20, 20, 5.0f); setColor(20, 20, 20);
    glPushMatrix();
    glTranslatef(0.0f, pilarTopY, profilZ + 0.05f);
    drawCube(12.0f, lisToscaHeight, 0.2f);
    glPopMatrix();

    // 5. PINTU & JENDELA DEPAN
    float pintuJendelaY = terasBaseHeight + 2.5f;
    float pintuW = 4.5f; float pintuH = 5.0f;
    float jendelaW = 4.0f; float jendelaH = 4.0f;
    float pintuJendelaZ = facadeZ + 0.05f;

    // Pintu Utama (Kaca Gelap dengan Gagang)
    drawMainGlassDoor(0.0f, pintuJendelaY, pintuJendelaZ, pintuW, pintuH);

    // Jendela Kiri Pintu
    drawDetailedWindow(-5.5f, pintuJendelaY, pintuJendelaZ, jendelaW, jendelaH);
    // Jendela Kanan Pintu
    drawDetailedWindow(5.5f, pintuJendelaY, pintuJendelaZ, jendelaW, jendelaH);

    // 6. POT DAN RAMP

    // POT
    float potX[] = { -8.0f, -6.0f, 6.0f, 8.0f };
    for (int i = 0; i < 4; i++) {
        drawPottedPlant(potX[i], terasZ + 1.0f);
    }

    // RAMP LANDAI PUTIH (Ramp Disabilitas)
    setMaterial(COLOR_WHITE, 20.0f); setColor(COLOR_WHITE);
    glPushMatrix();
    float rampX = wallWidth / 2.0f;
    float rampWidthActual = 8.0f;
    float rampDepthActual = 3.0f;

    // Ramp utama (Balok miring)
    glTranslatef(rampX, terasBaseY / 2.0f, terasZ + 3.0f);
    glRotatef(-3.0f, 1.0f, 0.0f, 0.0f);
    drawCube(rampWidthActual, terasBaseHeight, rampDepthActual);
    glPopMatrix();

    // Railing samping ramp
    setMaterial(COLOR_METAL, 80.0f); setColor(COLOR_METAL);
    glPushMatrix();
    glTranslatef(rampX + rampWidthActual / 2.0f, terasBaseHeight + 0.5f, terasZ + 3.0f);
    drawCube(0.1f, 1.0f, rampDepthActual);
    glPopMatrix();


    // TAMAN SAMPING (RUMPUT)
    float sideGrassZ = buildingZ - 0.05f;
    setMaterial(COLOR_GRASS, 5.0f); setColor(COLOR_GRASS);

    glPushMatrix(); // Kiri
    glTranslatef(-centerToSide, 0.0f, sideGrassZ);
    drawCube(sideBlockWidth, 0.2f, 10.0f);
    glPopMatrix();

    glPushMatrix(); // Kanan
    glTranslatef(centerToSide, 0.0f, sideGrassZ);
    drawCube(sideBlockWidth, 0.2f, 10.0f);
    glPopMatrix();

    // 7. ATAP LIMASAN MERAH
    float atapUtamaY = wallMaxY + 1.5f;
    float atapTerasY = pilarTopY + 1.0f;

    glPushMatrix(); // Atap Utama
    glTranslatef(0.0f, atapUtamaY, buildingZ - 0.5f);
    drawLimasan(32.0f, 12.0f, 6.0f);
    glPopMatrix();

    glPushMatrix(); // Atap Teras
    glTranslatef(0.0f, atapTerasY, terasZ);
    drawLimasan(32.0f, 3.5f, 2.0f);
    glPopMatrix();

    // MOBIL PARKIR (KOREKSI ARGUMEN)
    float carY = 0.5f;
    float carZ = 13.0f;

    // Mobil 1 (Biru: 0, 100, 150)
    glPushMatrix();
    glTranslatef(5.0f, carY, carZ);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawCar(0, 100, 150);
    glPopMatrix();

    // Mobil 2 (Silver: 150, 150, 150)
    glPushMatrix();
    glTranslatef(-5.0f, carY, carZ);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    drawCar(150, 150, 150);
    glPopMatrix();

}

// --- SETUP GLUT ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    // Posisi kamera awal diperbarui sedikit agar tidak terlalu jauh
    gluLookAt(0.0f, 10.0f, zoom * -1, 0.0f, 4.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);
    drawBuilding();
    glutSwapBuffers();
}
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = (float)w / h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, ratio, 1.0f, 150.0f);
    glMatrixMode(GL_MODELVIEW);
}
void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_RIGHT: angleY += 5.0f; break;
    case GLUT_KEY_LEFT: angleY -= 5.0f; break;
    case GLUT_KEY_UP: angleX -= 5.0f; break;
    case GLUT_KEY_DOWN: angleX += 5.0f; break;
    case GLUT_KEY_PAGE_UP: zoom += 2.0f; break;
    case GLUT_KEY_PAGE_DOWN: zoom -= 2.0f; break;
    }
    glutPostRedisplay();
}
void init() {
    // Warna langit (Clear Color)
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    // Pencahayaan
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    GLfloat light_pos[] = { 50.0f, 80.0f, 50.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    GLfloat ambientColor[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientColor);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Gedung FEB UNESA - FINAL TERDETAIL & AKURAT");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}