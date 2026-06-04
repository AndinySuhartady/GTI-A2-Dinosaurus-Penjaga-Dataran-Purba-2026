#include "scenes.h"
#include "globals.h"
#include "dinosaurs.h"
#include "environment.h"
#include "details.h"
#include "text.h"
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <ctime>

// ================= SCENE 1 =================
void runScene1(float time) {
    // ========== TAMPILAN AWAL (0 - 5 detik) ==========
    if(time < 5.0f) {
        drawText2DCenter("GTI A2 - Dinosaurus Penjaga Dataran Purba", 220);
        drawText2DCenter("Kelompok 8", 170);
        drawText2DCenter("Lab A2", 120);
        
        if(time < 0.1f) {
            camX = 0.0f; camY = 8.0f; camZ = 20.0f;
            lookX = 6.0f; lookY = 1.5f; lookZ = 2.0f;
        }
        targetCamX = 0.0f; targetCamY = 8.0f; targetCamZ = 20.0f;
        targetLookX = 6.0f; targetLookY = 1.5f; targetLookZ = 2.0f;
        isTalking = false;
        return;
    }
    
    // ========== KONTEN SETELAH 5 DETIK ==========
    if(time >= 5.0f && time < 10.0f) {
        isTalking = true;
        targetCamX = pteroX; targetCamZ = pteroZ + 14.0f;
        float progress = (time - 5.0f) / 5.0f;
        targetCamY = 5.0f + progress * 4.0f;
        targetLookX = pteroX; targetLookY = pteroY; targetLookZ = pteroZ;
    }
    else if(time >= 10.0f && time < 15.0f) {
        isTalking = false;
        targetCamX = pteroX; targetCamZ = pteroZ + 14.0f;
        targetCamY = 9.0f;
        targetLookX = pteroX; targetLookY = pteroY; targetLookZ = pteroZ;
    }
    else if(time >= 15.0f && time < 20.0f) {
        targetCamX = 0.0f; targetCamY = 7.0f; targetCamZ = 12.0f;
        targetLookX = 0.0f; targetLookY = 3.0f; targetLookZ = -6.0f;
    }
    else {
        targetCamX = 4.0f; targetCamY = 6.0f; targetCamZ = 18.0f;
        targetLookX = 6.0f; targetLookY = 1.2f; targetLookZ = 0.0f;
    }

    glPushMatrix(); glTranslatef(6,1.2f,0); glRotatef(-140.0f,0,1,0); drawTriceratops(stepAngle,0.0f); glPopMatrix();
    float jawS1 = isTalking ? (sin(time*15.0f)*0.5f+0.5f)*-20.0f : 0.0f;
    glPushMatrix(); glTranslatef(pteroX,pteroY,pteroZ); drawQuetzalcoatlus(wingAngle,jawS1); glPopMatrix();
    
    // Foodstore digeser ke belakang agar tidak overlap
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -8.0f);
    drawStore(0.0f);
    glPopMatrix();
    
    drawTelur(0,5); drawTelur(-5,-5); drawTelur(5,5);
    drawTelur(1.0f,6.0f); drawTelur(2.2f,5.8f); drawTelur(1.6f,7.0f);
    
    if(time >= 5.0f && time < 10.0f) drawText2D("Quetzalcoatlus: Langit terlihat aman hari ini.", 40, 90);
    if(time >= 15.0f && time < 20.0f) drawText2D("Triceratops: Pastikan telur tetap aman.", 40, 50);
    
    drawTimeframe();
}

// ================= SCENE 2 =================
void runScene2(float time) {
    float t = time - 25.0f;
    if(!scene2Initialized){ pteroX=18.0f; pteroY=12.0f; pteroZ=-4.0f; scene2Initialized=true; }
    float trexX=-6.0f, trexY=2.0f, trexZ=0.0f, trexJaw=0.0f, stepTRex=0.0f, shakeIntensity=0.0f, jawS2=0.0f;
    if(t<12.0f){
        trexX = -30.0f + (t/12.0f)*24.0f; stepTRex = t*10.0f; shakeIntensity = fabs(sin(stepTRex*2.0f))*0.1f;
        targetCamX=trexX+8.0f; targetCamY=4.0f; targetCamZ=12.0f; targetLookX=trexX+2.0f; targetLookY=2.5f; targetLookZ=0.0f;
    } else if(t<22.0f){
        trexX=-6.0f; stepTRex=0.0f; float landProgress=(t-12.0f)/10.0f;
        pteroX=40.0f-landProgress*22.0f; pteroY=12.0f-landProgress*9.5f; pteroZ=-2.0f-landProgress*2.0f;
        targetCamX=4.0f; targetCamY=7.0f; targetCamZ=24.0f; targetLookX=4.0f; targetLookY=3.5f; targetLookZ=-2.0f;
    } else if(t<30.0f){
        trexX=-6.0f; pteroX=18.0f; pteroY=2.5f; pteroZ=-4.0f; jawS2=(sin(time*14.0f)*0.5f+0.5f)*-22.0f;
        targetCamX=4.0f; targetCamY=5.5f; targetCamZ=18.0f; targetLookX=pteroX-4.0f; targetLookY=pteroY+1.0f; targetLookZ=pteroZ;
    } else {
        trexX=-6.0f; pteroX=18.0f; pteroY=2.5f; pteroZ=-4.0f; trexJaw=(sin(time*12.0f)*0.5f+0.5f)*-18.0f;
        targetCamX=8.0f; targetCamY=5.0f; targetCamZ=16.0f; targetLookX=trexX+3.0f; targetLookY=trexY+1.5f; targetLookZ=trexZ;
    }
    if(shakeIntensity>0.0f){
        camX+=((rand()%100)/100.0f-0.5f)*shakeIntensity;
        camY+=((rand()%100)/100.0f-0.5f)*shakeIntensity;
        camZ+=((rand()%100)/100.0f-0.5f)*shakeIntensity;
    }
    drawBatu(-10.0f,0.0f,8.0f,1.6f); drawBatu(15.0f,0.0f,-6.0f,1.2f);
    glPushMatrix(); glTranslatef(trexX,trexY,trexZ); drawTRex(stepTRex,trexJaw); glPopMatrix();
    glPushMatrix(); glTranslatef(pteroX,pteroY,pteroZ); glRotatef(180.0f,0,1,0); drawQuetzalcoatlus(wingAngle,jawS2); glPopMatrix();
    if(t<12.0f) drawText2D("[SUARA: Langkah kaki berat predator purba mengguncang area... DUM... DUM...]",50,90);
    else if(t<22.0f) drawText2D("[SUARA: Deru kepakan sayap raksasa, Quetzalcoatlus turun dari awan...]",50,90);
    else if(t>=22.0f && t<30.0f) drawText2D("Quetzalcoatlus: Hei Rex! Jangan buang tenagamu, semua pos pasokan buah di hutan ini sudah kosong!",50,50);
    else if(t>=30.0f && t<40.0f) drawText2D("T-Rex: Grrr... Aku tidak peduli, perutku sudah sangat lapar hari ini!",50,50);
    
    drawTimeframe();
}

// ================= SCENE 3&4 =================
void runScene3Dan4(float time) {
    float t = time - 65.0f; if(t>110.0f) t=110.0f;
    float trexX=-20.0f, trexZ=0.0f, triceX=35.0f, triceZ=0.0f, triceRotY=180.0f;
    float quetzalX=50.0f, quetzalY=22.0f, quetzalZ=0.0f, storeCT=0.0f;
    float stepTRex=0.0f, stepTricera=0.0f, trexLeanAngle=0.0f, trexJaw=0.0f, triceJaw=0.0f, quetzalJaw=0.0f;
    float eggX=-1.0f, eggZ=1.0f, eggWobble=0.0f, shake=0.0f;
    if(t<50.0f){
        if(t<15.0f){
            trexX = -20.0f + (t/15.0f)*16.0f; stepTRex = t*8.0f; triceX=35.0f; triceRotY=180.0f; shake = fabs(sin(stepTRex*2.0f))*0.12f;
        } else if(t<30.0f){
            trexX=-4.0f; stepTRex=0.0f; triceX=35.0f;
            if(t<18.0f){
                trexLeanAngle = sin((t-15.0f)*6.0f)*12.0f;
                trexJaw = (sin((t-15.0f)*10.0f)*0.5f+0.5f)*-15.0f;
                storeCT=0.0f; eggZ=1.0f;
            } else {
                float collapseT = t-18.0f;
                storeCT = (collapseT>4.0f)?1.2f:(collapseT/4.0f)*1.2f;
                if(t<22.0f){ eggZ = 1.0f + ((t-18.0f)/4.0f)*2.6f; shake=0.35f; }
                else { eggZ=3.6f; eggWobble = sin((t-22.0f)*25.0f)*15.0f; shake=0.03f; }
                trexJaw = -25.0f;
            }
        } else if(t<40.0f){
            trexX=-4.0f; storeCT=1.2f; eggZ=3.6f; float approachT = t-30.0f;
            triceX = 25.0f - (approachT/10.0f)*17.0f; stepTricera = approachT*20.0f; triceRotY=180.0f;
            shake = fabs(sin(stepTricera*2.0f))*0.06f;
        } else {
            trexX=-4.0f; storeCT=1.2f; eggZ=3.6f; triceX=8.0f; triceRotY=180.0f;
            if(t<45.0f) triceJaw = (sin(t*15.0f)*0.5f+0.5f)*-20.0f;
            else trexJaw = (sin(t*15.0f)*0.5f+0.5f)*-20.0f;
        }
        // Kamera Scene 3
        if(t<7.0f){ targetCamX=trexX+5.0f; targetCamY=0.6f; targetCamZ=trexZ+6.0f; targetLookX=trexX; targetLookY=0.2f; targetLookZ=trexZ; }
        else if(t<15.0f){ targetCamX=trexX-7.0f; targetCamY=1.2f; targetCamZ=trexZ+7.0f; targetLookX=trexX+2.0f; targetLookY=2.8f; targetLookZ=trexZ; }
        else if(t<18.0f){ targetCamX=trexX+2.5f; targetCamY=3.5f; targetCamZ=trexZ+3.0f; targetLookX=-2.5f; targetLookY=3.0f; targetLookZ=1.0f; }
        else if(t<22.0f){ targetCamX=6.0f; targetCamY=4.5f; targetCamZ=9.0f; targetLookX=0.0f; targetLookY=2.0f; targetLookZ=1.0f; }
        else if(t<26.0f){ targetCamX=eggX; targetCamY=0.8f; targetCamZ=eggZ+2.5f; targetLookX=eggX; targetLookY=0.4f; targetLookZ=eggZ; }
        else if(t<30.0f){ targetCamX=trexX+2.2f; targetCamY=3.2f; targetCamZ=trexZ+2.0f; targetLookX=trexX+2.2f; targetLookY=3.8f; targetLookZ=trexZ; }
        else if(t<35.0f){ targetCamX=14.0f; targetCamY=3.5f; targetCamZ=12.0f; targetLookX=6.0f; targetLookY=1.5f; targetLookZ=0.0f; }
        else if(t<40.0f){ targetCamX=trexX-1.5f; targetCamY=3.0f; targetCamZ=trexZ+4.5f; targetLookX=triceX-2.0f; targetLookY=2.0f; targetLookZ=triceZ; }
        else if(t<45.0f){ targetCamX=trexX+1.0f; targetCamY=3.5f; targetCamZ=trexZ+1.5f; targetLookX=triceX; targetLookY=2.2f; targetLookZ=triceZ; }
        else { targetCamX=triceX-1.0f; targetCamY=3.0f; targetCamZ=triceZ+1.5f; targetLookX=trexX; targetLookY=3.2f; targetLookZ=trexZ; }
    } else {
        float t4 = t-50.0f;
        storeCT=1.2f; triceZ=0.0f; triceRotY=180.0f;
        if(t4>=5.0f && t4<9.0f){ float stepT=t4-5.0f; trexX=-5.0f+(stepT/4.0f)*1.0f; stepTRex=stepT*6.0f; }
        else if(t4>=9.0f) trexX=-4.0f; else trexX=-5.0f;
        triceX=7.5f;
        if(t4<35.0f){ quetzalX=sin(t4*1.5f)*12.0f; quetzalZ=cos(t4*1.5f)*12.0f; quetzalY=22.0f; }
        else if(t4<50.0f){
            float swoopT=t4-35.0f;
            if(swoopT<5.0f){ float ratio=swoopT/5.0f; quetzalX=ratio*2.0f+(1.0f-ratio)*12.0f; quetzalY=ratio*4.0f+(1.0f-ratio)*22.0f; quetzalZ=ratio*2.0f+(1.0f-ratio)*12.0f; }
            else { quetzalX=2.0f; quetzalY=4.0f+sin((t4-40.0f)*3.0f)*0.3f; quetzalZ=2.0f; quetzalJaw=(sin(t4*18.0f)*0.5f+0.5f)*-25.0f; }
        } else { quetzalX=2.0f; quetzalY=5.5f; quetzalZ=2.0f; }
        if(t4>=15.0f && t4<20.0f) triceJaw = (sin(t4*15.0f)*0.5f+0.5f)*-20.0f;
        else if(t4>=20.0f && t4<25.0f) trexJaw = (sin(t4*15.0f)*0.5f+0.5f)*-20.0f;
        else if(t4>=25.0f && t4<30.0f) triceJaw = (sin(t4*15.0f)*0.5f+0.5f)*-20.0f;
        else if(t4>=30.0f && t4<35.0f) trexJaw = (sin(t4*15.0f)*0.5f+0.5f)*-20.0f;
        else if(t4>=43.0f && t4<50.0f) trexJaw = (sin(t4*15.0f)*0.5f+0.5f)*-20.0f;
        // Kamera Scene 4
        if(t4<3.0f){ targetCamX=trexX+4.5f; targetCamY=4.2f; targetCamZ=trexZ+3.0f; targetLookX=trexX+2.2f; targetLookY=4.0f; targetLookZ=trexZ; }
        else if(t4<6.0f){ targetCamX=triceX-1.7f; targetCamY=3.2f; targetCamZ=triceZ+3.0f; targetLookX=triceX-2.7f; targetLookY=3.0f; targetLookZ=triceZ; }
        else if(t4<9.0f){ targetCamX=15.0f; targetCamY=3.5f; targetCamZ=7.0f; targetLookX=9.5f; targetLookY=1.8f; targetLookZ=0.0f; }
        else if(t4<12.0f){ targetCamX=0.0f; targetCamY=8.0f; targetCamZ=12.0f; targetLookX=quetzalX; targetLookY=quetzalY; targetLookZ=quetzalZ; }
        else if(t4<15.0f){ targetCamX=2.0f; targetCamY=3.5f; targetCamZ=8.0f; targetLookX=1.0f; targetLookY=1.8f; targetLookZ=0.0f; }
        else if(t4<20.0f){ targetCamX=trexX-1.5f; targetCamY=3.5f; targetCamZ=trexZ+3.0f; targetLookX=triceX-1.0f; targetLookY=2.5f; targetLookZ=triceZ; }
        else if(t4<25.0f){ targetCamX=triceX+1.5f; targetCamY=3.5f; targetCamZ=triceZ+3.0f; targetLookX=trexX+1.0f; targetLookY=3.0f; targetLookZ=trexZ; }
        else if(t4<30.0f){ targetCamX=trexX-1.5f; targetCamY=3.5f; targetCamZ=trexZ+3.0f; targetLookX=triceX-1.0f; targetLookY=2.5f; targetLookZ=triceZ; }
        else if(t4<35.0f){ targetCamX=triceX+1.5f; targetCamY=3.5f; targetCamZ=triceZ+3.0f; targetLookX=trexX+1.0f; targetLookY=3.0f; targetLookZ=trexZ; }
        else if(t4<43.0f){ targetCamX=quetzalX+5.5f; targetCamY=quetzalY+2.5f; targetCamZ=quetzalZ+6.5f; targetLookX=quetzalX+0.5f; targetLookY=quetzalY+1.2f; targetLookZ=quetzalZ; }
        else if(t4<50.0f){ targetCamX=3.5f; targetCamY=5.5f; targetCamZ=7.5f; targetLookX=-2.5f; targetLookY=2.8f; targetLookZ=0.5f; }
        else { targetCamX=2.0f+sin(t4*0.5f)*14.0f; targetCamY=4.5f; targetCamZ=cos(t4*0.5f)*14.0f; targetLookX=2.0f; targetLookY=2.0f; targetLookZ=0.0f; }
    }
    if(shake>0.0f){
        camX+=((rand()%100)/100.0f-0.5f)*shake;
        camY+=((rand()%100)/100.0f-0.5f)*shake;
        camZ+=((rand()%100)/100.0f-0.5f)*shake;
    }
    glPushMatrix(); glTranslatef(0,0,0); drawStore(storeCT); glPopMatrix();
    if(t<50.0f){
        if(t>=18.0f){
            float flyTime=t-18.0f, ft=(flyTime>1.2f)?1.2f:flyTime;
            glPushMatrix(); glTranslatef(-3.0f-ft*3.0f,4.0f-ft*ft*2.5f,ft*3.0f); glRotatef(ft*400.0f,1,1,0); drawFruitPile(0,0,0,0.9f,0.2f,0.1f); glPopMatrix();
            glPushMatrix(); glTranslatef(2.0f+ft*2.5f,3.0f-ft*ft*2.0f,ft*2.5f); glRotatef(ft*300.0f,0,1,1); drawFruitPile(0,0,0,0.95f,0.7f,0.12f); glPopMatrix();
        }
        drawTelur(1.2f,0.5f);
        glPushMatrix(); glTranslatef(eggX,0.46f,eggZ); if(eggWobble!=0.0f) glRotatef(eggWobble,1,0,0); drawTelur(0,0); glPopMatrix();
    } else {
        glPushMatrix(); glTranslatef(-6.6f,0.4f,3.6f); drawFruitPile(0,0,0,0.9f,0.2f,0.1f); glPopMatrix();
        glPushMatrix(); glTranslatef(5.0f,0.4f,3.0f); drawFruitPile(0,0,0,0.95f,0.7f,0.12f); glPopMatrix();
        glPushMatrix(); glTranslatef(-5.8f,0.4f,4.8f); drawFruitPile(0,0,0,0.2f,0.8f,0.2f); glPopMatrix();
        drawTelur(11.5f,0.5f); drawTelur(12.3f,-0.5f);
        glPushMatrix(); glTranslatef(quetzalX,quetzalY,quetzalZ);
        if((t-50.0f)>=35.0f) glRotatef(150.0f,0,1,0); else glRotatef((t-50.0f)*40.0f,0,1,0);
        drawQuetzalcoatlus(wingAngle,quetzalJaw); glPopMatrix();
    }
    glPushMatrix(); glTranslatef(trexX,2.0f,trexZ); if(trexLeanAngle!=0.0f) glRotatef(trexLeanAngle,0,0,1); drawTRex(stepTRex,trexJaw); glPopMatrix();
    if(t>=30.0f){ glPushMatrix(); glTranslatef(triceX,2.0f,triceZ); glRotatef(triceRotY,0,1,0); drawTriceratops(stepTricera,triceJaw); glPopMatrix(); }
    // Shadows
    glDisable(GL_LIGHTING); glColor3f(0.15f,0.15f,0.15f);
    float light_shadow[]={15,25,10,1}, plane_n[]={0,1,0}, plane_e[]={0,0.05f,0};
    glPushMatrix(); glShadowProjection(light_shadow,plane_e,plane_n); glTranslatef(trexX,2.0f,trexZ); if(trexLeanAngle!=0.0f) glRotatef(trexLeanAngle,0,0,1); drawTRex(stepTRex,0); glPopMatrix();
    if(t>=30.0f){ glPushMatrix(); glShadowProjection(light_shadow,plane_e,plane_n); glTranslatef(triceX,2.0f,triceZ); glRotatef(triceRotY,0,1,0); drawTriceratops(stepTricera,0); glPopMatrix(); }
    if(t>=85.0f){ glPushMatrix(); glShadowProjection(light_shadow,plane_e,plane_n); glTranslatef(quetzalX,quetzalY,quetzalZ); glRotatef(150.0f,0,1,0); drawQuetzalcoatlus(wingAngle,0); glPopMatrix(); }
    glEnable(GL_LIGHTING);
    // Dialog
    if(t<50.0f){
        if(t<15.0f) drawText2D("[SUARA: Langkah kaki berat bergetar... DUM... DUM...]",50,90);
        else if(t<18.0f) drawText2D("[SUARA: T-Rex mendengus lapar, mencoba meraih buah...]",50,90);
        else if(t<22.0f) drawText2D("[SUARA: BRAAAKKK! Rak Makanan Food Store Roboh Berserakan!]",50,90);
        else if(t<30.0f) drawText2D("[SUARA: KRAAAK... Telur menggelinding hampir pecah! T-Rex panik!]",50,90);
        else if(t<40.0f) drawText2D("[SUARA: Langkah kaki cepat Triceratops berlari mendekat!]",50,90);
        if(t>=40.0f && t<45.0f) drawText2D("Triceratops: Berhenti! Kamu membuat kekacauan besar!",50,50);
        else if(t>=45.0f && t<50.0f) drawText2D("T-Rex: Aku tidak sengaja, aku sangat lapar!",50,50);
    } else {
        float t4=t-50.0f;
        if(t4<15.0f){ drawText2D("[SUARA: Musik menegangkan dimulai... Triceratops memasang posisi defensif...]",50,90); if(t4>=5.0f && t4<9.0f) drawText2D("[SUARA: T-Rex menggeram lapar maju selangkah, tanah bergetar...]",50,60); }
        else if(t4>=15.0f && t4<20.0f) drawText2D("Triceratops: Pergi menjauh dari area sarang telur ini!",50,50);
        else if(t4>=20.0f && t4<25.0f) drawText2D("T-Rex: Aku terpaksa kemari, aku tidak punya pasokan makanan lain...",50,50);
        else if(t4>=25.0f && t4<30.0f) drawText2D("Triceratops: Kamu terlalu ceroboh dan berbahaya! Lihat tokomu hancur!",50,50);
        else if(t4>=30.0f && t4<35.0f) drawText2D("T-Rex: Tanganku terlalu kecil untuk mengontrol keseimbangan tubuhku...",50,50);
        else if(t4>=35.0f && t4<43.0f){ drawText2D("[SUARA: SKREEECH!!! Quetzalcoatlus memekik kencang turun dari langit!]",50,90); drawText2D("Quetzalcoatlus: SKREEECH! Pergi, T-Rex! Kami tidak aman bersamamu di sini!",50,50); }
        else if(t4>=43.0f && t4<50.0f) drawText2D("T-Rex: Mengapa kalian selalu mengusirku? Aku hanya butuh sedikit makan...",50,50);
        else drawText2D("[T-Rex terpojok... Ketegangan di antara para dinosaurus purba memuncak...]",50,90);
    }
    
    drawTimeframe();
}

// ================= SCENE 5 =================
void runScene5(float time) {
    float t = time - 175.0f;
    if(!scene5Initialized){ 
        trex5={-15,1.4f,0,1.0f,0,SAD,WALKING}; 
        raptor={25,1.4f,0,0.5f,180,NORMAL,IDLE}; 
        ptero5={28,5.0f,-5,0.5f,180,NORMAL,IDLE}; 
        scene5Initialized=true; 
    }
    if(t<5.0f){
        trex5.state=WALKING; trex5.pos_x += 1.0f*deltaTime;
        cam5.x=trex5.pos_x+18.0f; cam5.y=trex5.pos_y+6.0f; cam5.z=trex5.pos_z+18.0f;
        cam5.targetX=trex5.pos_x+2.2f; cam5.targetY=trex5.pos_y+1.8f; 
        cam5.targetZ=trex5.pos_z;
    } else if(t>=5.0f && t<12.0f){
        trex5.state=IDLE; float zoom=(t-5.0f)/7.0f;
        cam5.x=trex5.pos_x+18.0f-zoom*8.0f; cam5.y=trex5.pos_y+6.0f-zoom*2.5f; cam5.z=trex5.pos_z+18.0f-zoom*8.0f;
        cam5.targetX=trex5.pos_x+2.2f; cam5.targetY=trex5.pos_y+1.8f; 
        cam5.targetZ=trex5.pos_z;
    } else if(t>=12.0f && t<30.0f){
        raptor.state=IDLE; ptero5.state=IDLE; raptor.rot=180.0f; ptero5.rot=180.0f;
        cam5.x=raptor.pos_x+15.0f; cam5.y=raptor.pos_y+6.0f; cam5.z=raptor.pos_z+18.0f;
        cam5.targetX=raptor.pos_x-3.0f; cam5.targetY=raptor.pos_y+1.0f; 
        cam5.targetZ=raptor.pos_z;
    } else if(t>=30.0f && t<42.0f){
        raptor.state=WALKING; ptero5.state=WALKING;
        raptor.pos_x -= 2.3f*deltaTime; ptero5.pos_x -= 2.5f*deltaTime;
        cam5.x=raptor.pos_x+15.0f; cam5.y=raptor.pos_y+6.0f; cam5.z=raptor.pos_z+18.0f;
        cam5.targetX=raptor.pos_x-3.0f; cam5.targetY=raptor.pos_y+1.0f; 
        cam5.targetZ=raptor.pos_z;
    } else {
        raptor.state=IDLE; ptero5.state=IDLE; trex5.mood=NORMAL;
    }
    gluLookAt(cam5.x,cam5.y,cam5.z, cam5.targetX,cam5.targetY,cam5.targetZ, 0,1,0);
    
    // Ground
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, groundTex); glDisable(GL_LIGHTING);
    glBegin(GL_QUADS); glColor3f(1,1,1);
    glTexCoord2f(0,0); glVertex3f(-100,0,-100);
    glTexCoord2f(40,0); glVertex3f(100,0,-100);
    glTexCoord2f(40,40); glVertex3f(100,0,100);
    glTexCoord2f(0,40); glVertex3f(-100,0,100);
    glEnd(); glEnable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
    
    drawBatu(-12,0,12,1.5); drawBatu(18,0,8,1); drawBatu(-20,0,-12,2);
    drawAwan(-20,20,-30,2,false); drawAwan(15,25,-40,3,false); drawAwan(40,18,-20,2.5,false); drawAwan(-40,22,-10,2.8,false);
    
    // Render dino dengan animasi menggunakan stepAngle
    float stepTrex5 = (trex5.state==WALKING) ? stepAngle * trex5.anim_speed : 0;
    float headTilt = (trex5.mood==SAD) ? -25.0f : 0;
    glPushMatrix(); 
    glTranslatef(trex5.pos_x, trex5.pos_y, trex5.pos_z); 
    glRotatef(trex5.rot,0,1,0); 
    drawTRex(stepTrex5,0,false,false,headTilt,0); 
    glPopMatrix();
    
    float stepRap = (raptor.state==WALKING) ? stepAngle * raptor.anim_speed : 0;
    glPushMatrix(); 
    glTranslatef(raptor.pos_x, raptor.pos_y, raptor.pos_z); 
    glRotatef(raptor.rot,0,1,0); 
    drawTriceratops(stepRap,0,false,false,0); 
    glPopMatrix();
    
    float wing5 = (ptero5.state==WALKING) ? stepAngle * ptero5.anim_speed * 40.0f : stepAngle * ptero5.anim_speed * 6.0f;
    glPushMatrix(); 
    glTranslatef(ptero5.pos_x, ptero5.pos_y, ptero5.pos_z); 
    glRotatef(ptero5.rot,0,1,0); 
    drawQuetzalcoatlus(wing5,0,false,false); 
    glPopMatrix();
    
    // Shadows
    float light_shadow5[]={15,25,10,1}, plane_n5[]={0,1,0}, plane_e5[]={0,0.1f,0};
    glDisable(GL_LIGHTING); glColor3f(0.2,0.2,0.2);
    glPushMatrix(); glShadowProjection(light_shadow5,plane_e5,plane_n5); glTranslatef(trex5.pos_x,trex5.pos_y,trex5.pos_z); glRotatef(trex5.rot,0,1,0); drawTRex(0,0); glPopMatrix();
    glPushMatrix(); glShadowProjection(light_shadow5,plane_e5,plane_n5); glTranslatef(raptor.pos_x,raptor.pos_y,raptor.pos_z); glRotatef(raptor.rot,0,1,0); drawTriceratops(0,0); glPopMatrix();
    glPushMatrix(); glShadowProjection(light_shadow5,plane_e5,plane_n5); glTranslatef(ptero5.pos_x,ptero5.pos_y,ptero5.pos_z); glRotatef(ptero5.rot,0,1,0); drawQuetzalcoatlus(0,0); glPopMatrix();
    glEnable(GL_LIGHTING);
    
    for(int i=0;i<300;i++) drawPohon(tree[i].x,tree[i].z);
    drawTelur(28,2); drawTelur(27,0); drawTelur(29,1);
    
    // Dialog
    if(t<5.0f) drawText2DCenter("T-Rex: Aku kesepian...",150);
    else if(t>=5.0f && t<12.0f){ drawHungerLines(trex5.pos_x+1.0f,trex5.pos_y+3.0f,trex5.pos_z+1.0f); drawText2DCenter("T-Rex: Aku sendirian... dan kelaparan...",150); }
    else if(t>=12.0f && t<18.0f) drawText2DCenter("Raptor: Aku merasa bersalah mengusir T-Rex.",150);
    else if(t>=18.0f && t<24.0f) drawText2DCenter("Ptero: Dia terlihat sangat lapar...",150);
    else if(t>=24.0f && t<30.0f) drawText2DCenter("Raptor: Ya, kasihan sekali dia. Ayo kita susul dia!",150);
    else if(t>=42.0f && t<48.0f) drawText2DCenter("Ptero: Hei T-Rex! Maafkan kami karena telah mengusirmu!",150);
    else if(t>=48.0f && t<55.0f) drawText2DCenter("Raptor: Ya, kami sadar kami salah.",150);
    
    drawTimeframe();
}

// ================= SCENE 6 =================
void runScene6(float time) {
    float t = time - 230.0f;
    glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
    int flashChance = (t > 15.0f) ? 8 : 2;
    if (rand() % 100 < flashChance) 
        glClearColor(0.8f, 0.8f, 0.9f, 1.0f);

    // Kamera dinamis mengikuti T-Rex
    float camX6 = trex5.pos_x + 5.0f;
    float camY6 = 8.0f;
    float camZ6 = 20.0f;
    gluLookAt(camX6, camY6, camZ6, trex5.pos_x, 2.0f, trex5.pos_z, 0, 1, 0);

    // Ground
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, groundTex);
    glDisable(GL_LIGHTING);
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0, 0); glVertex3f(-100, 0, -100);
    glTexCoord2f(40, 0); glVertex3f(100, 0, -100);
    glTexCoord2f(40, 40); glVertex3f(100, 0, 100);
    glTexCoord2f(0, 40); glVertex3f(-100, 0, 100);
    glEnd();
    glEnable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // Batu dan awan badai
    drawBatu(-12, 0, 12, 1.5);
    drawBatu(18, 0, 8, 1);
    drawBatu(-20, 0, -12, 2);
    drawAwan(-20, 20, -30, 2, true);
    drawAwan(15, 25, -40, 3, true);
    drawAwan(40, 18, -20, 2.5, true);
    drawAwan(-40, 22, -10, 2.8, true);

    // Animasi pohon tumbang dan rotasi dinosaurus karena angin
    if (t >= 20.0f && t < 40.0f) {
        if (fallingTree.rotZ < 25.0f) fallingTree.rotZ += 2.0f * deltaTime;
        ptero5.rot = sin(globalTime * 10.0f) * 10.0f;
        raptor.rot = sin(globalTime * 8.0f) * 5.0f;
    } else if (t >= 40.0f) {
        if (fallingTree.rotZ < 50.0f) fallingTree.rotZ += 5.0f * deltaTime;
        ptero5.rot = sin(globalTime * 20.0f) * 20.0f;
        raptor.rot = sin(globalTime * 15.0f) * 10.0f;
    }

    // Render dinosaurus dengan animasi kaki menggunakan stepAngle
    float stepT6 = (trex5.state == WALKING) ? stepAngle * trex5.anim_speed : 0;
    glPushMatrix();
    glTranslatef(trex5.pos_x, trex5.pos_y, trex5.pos_z);
    glRotatef(trex5.rot, 0, 1, 0);
    drawTRex(stepT6, 0);
    glPopMatrix();

    float stepR6 = (raptor.state == WALKING) ? stepAngle * raptor.anim_speed : 0;
    glPushMatrix();
    glTranslatef(raptor.pos_x, raptor.pos_y, raptor.pos_z);
    glRotatef(raptor.rot, 0, 1, 0);
    drawTriceratops(stepR6, 0);
    glPopMatrix();

    float wing6 = stepAngle * 15.0f;
    glPushMatrix();
    glTranslatef(ptero5.pos_x, ptero5.pos_y, ptero5.pos_z);
    glRotatef(ptero5.rot, 0, 1, 0);
    drawQuetzalcoatlus(wing6, 0);
    glPopMatrix();

    // Pohon yang tumbang
    drawPohonRot(fallingTree.x, fallingTree.z, fallingTree.rotZ);
    drawRain(200);

    // Pohon-pohon lain
    for (int i = 0; i < 300; i++) 
        drawPohon(tree[i].x, tree[i].z);

    // Telur dalam bahaya
    drawTelur(1, 1);
    drawTelur(-1, -1);
    drawTelur(0, 2);

    // Dialog
    if (t >= 55.0f && t < 75.0f) 
        drawText2DCenter("Ptero: Anginnya semakin kencang!", 150);
    else if (t >= 75.0f && t < 95.0f) 
        drawText2DCenter("Raptor: Pohon itu mau tumbang!", 150);
    else if (t >= 95.0f) 
        drawText2DCenter("Ptero: Telurnya dalam bahaya!", 150);

    drawTimeframe();
}

// ================= SCENE 7 =================
void runScene7(float time) {
    float t = time - 290.0f;
    float trexAnimStep = stepAngle * 5.0f;
    float wingAngle7 = wingAngle;
    glClearColor(0.22f,0.40f,0.50f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    
    float trexX = TREX_START_X, trexZ = TREX_Z, trexRotY = 0.0f;
    bool trexTalking = (t >= 31.5f && t < 35.0f), trexHoldTree = false;
    float triceX = TRICE_START_X, triceZ = TRICE_Z, triceRotY = 0.0f, triceStep = 0.0f;
    bool triceTalking = false, triceHoldEgg = false, triceSayThanks = (t >= 28.0f && t < 31.5f);
    float quetzX = QUETZ_START_X, quetzY = QUETZ_START_Y, quetzRotY = 180.0f;
    bool quetzTalking = false, quetzHoldEgg = false;
    float treeFallAngle = 0.0f;
    bool egg1Carried = false, egg2Carried = false;

    // Timeline (sama seperti asli, menggunakan t)
    if(t < 4.0f) {
        triceX = TRICE_START_X; triceRotY = 90.0f; triceTalking = true;
    } else if(t < 6.0f) {
        triceX = TRICE_START_X; triceRotY = 90.0f; triceTalking = (t < 5.5f);
    } else if(t < 10.0f) {
        float qt = t - 6.0f;
        quetzY = QUETZ_START_Y + qt * 0.8f;
        quetzX = QUETZ_START_X - qt * 0.5f;
        triceX = TRICE_START_X; triceRotY = 45.0f;
        quetzTalking = (t < 9.0f);
    } else if(t < 20.0f) {
        float rt = t - 10.0f;
        trexX = TREX_START_X + rt * ((TREX_HOLD_X - TREX_START_X) / 10.0f);
        trexRotY = 0.0f;
        triceX = TRICE_START_X;
        quetzY = QUETZ_START_Y + (t - 6.0f) * 0.8f;
        quetzX = QUETZ_START_X - (t - 6.0f) * 0.5f;
    } else if(t < 24.0f) {
        trexX = TREX_HOLD_X; trexRotY = 0.0f;
        treeFallAngle = (t - 20.0f) * 5.0f;
        quetzY = QUETZ_START_Y + (t - 6.0f) * 0.8f;
        quetzX = QUETZ_START_X - (t - 6.0f) * 0.5f;
        triceX = TRICE_START_X; triceRotY = 0.0f;
    } else if(t < 32.0f) {
        float rt = t - 24.0f;
        trexX = TREX_HOLD_X; trexRotY = 0.0f;
        treeFallAngle = (rt < 1.5f) ? 20.0f + rt * (TREE_HELD_ANGLE - 20.0f) / 1.5f : TREE_HELD_ANGLE;
        trexHoldTree = (rt > 0.8f);
        quetzY = QUETZ_START_Y + (t - 6.0f) * 0.5f;
        quetzX = QUETZ_START_X - (t - 6.0f) * 0.3f;
        triceX = TRICE_START_X; triceRotY = 0.0f;
    } else if(t < 42.0f) {
        float qt = t - 32.0f;
        trexX = TREX_HOLD_X; treeFallAngle = TREE_HELD_ANGLE; trexHoldTree = true;
        quetzTalking = (t < 36.0f);
        quetzHoldEgg = (t >= 36.0f);
        egg1Carried = (t >= 36.0f);
        if(qt < 4.0f) {
            quetzX = EGG1_X + 5.0f - qt * 1.25f;
            quetzY = 8.0f - qt * 1.5f;
            quetzRotY = 180.0f;
        } else {
            float ft = qt - 4.0f;
            quetzX = EGG1_X + ft * 2.0f;
            quetzY = 2.0f + ft * 2.0f;
            float turnT = (ft < 3.0f) ? ft / 3.0f : 1.0f;
            quetzRotY = 180.0f - turnT * 180.0f;
        }
        triceX = TRICE_START_X; triceRotY = 0.0f;
    } else if(t < 55.0f) {
        float tt = t - 42.0f;
        treeFallAngle = TREE_HELD_ANGLE;
        trexX = TREX_HOLD_X; trexHoldTree = true;
        quetzHoldEgg = true; egg1Carried = true;
        float flyT = t - 36.0f;
        quetzX = EGG1_X + flyT * 2.5f;
        quetzY = 2.0f + flyT * 2.0f;
        quetzRotY = 0.0f;
        triceHoldEgg = true; egg2Carried = true;
        if(tt < 2.0f) {
            triceX = TRICE_START_X; triceZ = TRICE_Z; triceRotY = 90.0f;
            triceStep = 0.0f;
        } else if(tt < 5.0f) {
            float st = tt - 2.0f;
            triceRotY = 0.0f;
            triceX = TRICE_START_X + st * 2.2f;
            triceZ = TRICE_Z - st * 1.0f;
            triceStep = stepAngle * 4.0f;
        } else {
            float wt = tt - 5.0f;
            triceRotY = 0.0f;
            triceX = TRICE_START_X + 4.4f + wt * 1.8f;
            triceZ = TRICE_Z - 3.0f;
            triceStep = stepAngle * 8.0f;
        }
    } else {
        treeFallAngle = TREE_HELD_ANGLE;
        trexX = TREX_HOLD_X; trexHoldTree = true;
        triceX = TRICE_START_X + 4.4f + 13.0f * 1.8f;
        triceZ = TRICE_Z - 3.0f;
        triceHoldEgg = true; egg2Carried = true;
        quetzHoldEgg = true; egg1Carried = true;
        triceStep = stepAngle * 8.0f;
    }

    // Kamera (tetap menggunakan t untuk transisi)
    float camX7, camY7, camZ7, lookX7, lookY7, lookZ7;
    if(t < 2.0f) {
        camX7 = triceX + 6.0f; camY7 = 4.0f; camZ7 = triceZ;
        lookX7 = triceX + 1.0f; lookY7 = 2.5f; lookZ7 = triceZ;
    } else if(t < 4.0f) {
        camX7 = triceX; camY7 = 4.0f; camZ7 = triceZ + 8.0f;
        lookX7 = triceX; lookY7 = 2.5f; lookZ7 = triceZ;
    } else if(t < 6.0f) {
        camX7 = triceX - 2.0f; camY7 = 5.0f; camZ7 = triceZ + 10.0f;
        lookX7 = BIG_TREE_X; lookY7 = 1.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 8.0f) {
        camX7 = quetzX + 8.0f; camY7 = quetzY + 1.0f; camZ7 = 5.0f;
        lookX7 = quetzX; lookY7 = quetzY; lookZ7 = 0.0f;
    } else if(t < 10.0f) {
        camX7 = quetzX; camY7 = quetzY + 3.0f; camZ7 = 12.0f;
        lookX7 = quetzX; lookY7 = quetzY; lookZ7 = 0.0f;
    } else if(t < 15.0f) {
        camX7 = trexX; camY7 = 18.0f; camZ7 = trexZ + 8.0f;
        lookX7 = trexX + 3.0f; lookY7 = 0.0f; lookZ7 = trexZ;
    } else if(t < 20.0f) {
        camX7 = trexX + 1.0f; camY7 = 3.5f; camZ7 = trexZ + 8.0f;
        lookX7 = trexX + 3.0f; lookY7 = 2.0f; lookZ7 = trexZ;
    } else if(t < 21.0f) {
        camX7 = BIG_TREE_X + 12.0f; camY7 = 20.0f; camZ7 = BIG_TREE_Z + 8.0f;
        lookX7 = BIG_TREE_X; lookY7 = 5.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 26.0f) {
        camX7 = BIG_TREE_X - 14.0f; camY7 = 5.0f; camZ7 = BIG_TREE_Z;
        lookX7 = BIG_TREE_X; lookY7 = 5.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 28.0f) {
        camX7 = BIG_TREE_X + 8.0f; camY7 = 5.0f; camZ7 = BIG_TREE_Z + 3.0f;
        lookX7 = BIG_TREE_X - 4.0f; lookY7 = 4.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 30.0f) {
        camX7 = trexX; camY7 = 20.0f; camZ7 = trexZ + 5.0f;
        lookX7 = BIG_TREE_X; lookY7 = 2.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 32.0f) {
        camX7 = BIG_TREE_X + 18.0f; camY7 = 8.0f; camZ7 = BIG_TREE_Z + 15.0f;
        lookX7 = BIG_TREE_X; lookY7 = 3.0f; lookZ7 = BIG_TREE_Z;
    } else if(t < 36.0f) {
        camX7 = quetzX + 8.0f; camY7 = quetzY + 2.0f; camZ7 = 5.0f;
        lookX7 = quetzX - 2.0f; lookY7 = quetzY; lookZ7 = 0.0f;
    } else if(t < 42.0f) {
        camX7 = 30.0f; camY7 = 15.0f; camZ7 = 30.0f;
        lookX7 = 5.0f; lookY7 = 5.0f; lookZ7 = 5.0f;
    } else if(t < 48.0f) {
        camX7 = triceX + 2.0f; camY7 = 5.0f; camZ7 = triceZ + 12.0f;
        lookX7 = triceX + 3.0f; lookY7 = 2.0f; lookZ7 = triceZ;
    } else {
        camX7 = 20.0f; camY7 = 12.0f; camZ7 = 28.0f;
        lookX7 = triceX; lookY7 = 2.0f; lookZ7 = triceZ;
    }
    gluLookAt(camX7, camY7, camZ7, lookX7, lookY7, lookZ7, 0, 1, 0);

    // Lighting
    GLfloat pos7[] = {15, 30, 10, 1}, amb7[] = {0.23f, 0.23f, 0.28f, 1}, diff7[] = {0.65f, 0.65f, 0.60f, 1};
    glLightfv(GL_LIGHT0, GL_POSITION, pos7);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb7);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff7);

    // Grid ground
    glDisable(GL_LIGHTING);
    for(int ix = -10; ix <= 10; ix++) {
        for(int iz = -10; iz <= 10; iz++) {
            float bx = ix * 10.0f, bz = iz * 10.0f;
            float gr = (((ix + iz) % 2) == 0) ? 0.35f : 0.40f;
            glColor3f(0.20f, gr, 0.18f);
            glBegin(GL_QUADS);
            glVertex3f(bx, 0, bz); glVertex3f(bx + 10, 0, bz);
            glVertex3f(bx + 10, 0, bz + 10); glVertex3f(bx, 0, bz + 10);
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);

    // Pohon-pohon
    drawPohonSekitarBesar(BIG_TREE_X, BIG_TREE_Z, 10.0f);
    float pohonPos[16][2] = {
        {-28,-22},{-22,-32},{-38,-10},{-32,18},{-26,30},{-18,-20},{32,-22},{38,12},
        {24,-32},{30,28},{22,22},{-6,-30},{6,-36},{20,-28},{-20,6},{-16,20}
    };
    for(int i = 0; i < 16; i++) drawPohon(pohonPos[i][0], pohonPos[i][1]);
    drawPohonBesar(BIG_TREE_X, BIG_TREE_Z, treeFallAngle);
    if(!egg1Carried) drawTelur(EGG1_X, EGG1_Z, 0.0f, 0.8f);
    if(!egg2Carried) drawTelur(EGG2_X, EGG2_Z, 0.0f, 0.8f);
    drawBatu(-12, 0, 12, 1.5); drawBatu(18, 0, -8, 1); drawBatu(-20, 0, -12, 2);
    drawAwan(-15, 22, -25, 2.5, true); drawAwan(10, 25, -35, 3, true);

    float trexRenderZ = (t < 10.0f) ? trexZ : ((t < 20.0f) ? trexZ + ((t - 10.0f) / 10.0f) * (BIG_TREE_Z - trexZ) : BIG_TREE_Z);
    glPushMatrix();
    glTranslatef(trexX, 2.0f, trexRenderZ);
    glRotatef(trexRotY, 0, 1, 0);
    drawTRex(trexAnimStep, 0, trexTalking, trexHoldTree, 0.0f, 0.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(triceX, 2.0f, triceZ);
    glRotatef(triceRotY, 0, 1, 0);
    drawTriceratops(triceStep, 0, triceTalking || triceSayThanks, triceHoldEgg, 0.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(quetzX, quetzY, 0.0f);
    glRotatef(quetzRotY, 0, 1, 0);
    drawQuetzalcoatlus(wingAngle7, 0, quetzTalking, quetzHoldEgg);
    glPopMatrix();

    drawRain(350);

    // Dialog
    if(t >= 0.5f && t < 4.0f) drawText2DCenter("Triceratops: Telurnya! Telurnya ada di sana!");
    else if(t >= 7.0f && t < 9.5f) drawText2DCenter("Quetzalcoatlus: Awas ! pohonnya jatuh!");
    else if(t >= 28.0f && t < 31.5f) drawText2DCenter("Triceratops: Makasih T-Rex sudah menahannya!");
    else if(t >= 31.5f && t < 35.0f) drawText2DCenter("T-Rex: Cepat ambil telurnya! Aku tidak kuat lama-lama!");
    else if(t >= 35.0f && t < 38.5f) drawText2DCenter("Quetzalcoatlus: Syukurlah! Telur aman!");

    drawTimeframe();
}

// ================= SCENE 8 =================
void runScene8(float time) {
    float t8 = time - 346.0f;
    float wingAngle8 = wingAngle;
    float stepAnim = stepAngle;
    const float FOOD_STORE_END = 36.0f, FADE_END = 42.0f;
    int phase = (t8 < FOOD_STORE_END) ? 1 : ((t8 < FADE_END) ? 2 : 3);
    float fadeAlpha = 0.0f;
    if(t8 >= 36.0f && t8 < 42.0f) fadeAlpha = (t8 - 36.0f) / 6.0f;

    if(phase == 1) glClearColor(0.45f, 0.72f, 0.98f, 1.0f);
    else if(phase == 2) glClearColor(0, 0, 0, 1);
    else {
        float sunset = ((t8 - 42.0f) < 12.0f) ? (t8 - 42.0f) / 12.0f : 1.0f;
        glClearColor(0.45f + 0.53f * sunset, 0.72f - 0.27f * sunset, 0.98f - 0.76f * sunset, 1.0f);
    }
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float camX8, camY8, camZ8, lookX8, lookY8, lookZ8;
    float lightPos[4], lightAmb[4], lightDiff[4];
    float planeN[3] = {0, 1, 0}, planeE[3] = {0, 0.05f, 0};

    if(phase == 1) {
        float triceLift = tiptoeLift(t8, 0.0f, 14.0f);
        float trexLift = tiptoeLift(t8, 14.0f, 28.0f);
        float trexNod = headNodAngle(t8, 14.0f, 28.0f);
        float stepTrice = stepAnim * 6.0f;
        float stepTrex = stepAnim * 6.0f;

        if(t8 < 9.0f) {
            camX8 = TRICE8_X + 9.0f; camY8 = 4.5f; camZ8 = TRICE8_Z + 2.0f;
            lookX8 = TRICE8_X + 1.0f; lookY8 = 2.8f + triceLift; lookZ8 = TRICE8_Z;
        } else if(t8 < 23.0f) {
            camX8 = TREX8_X - 9.0f; camY8 = 4.5f; camZ8 = TREX8_Z + 2.0f;
            lookX8 = TREX8_X - 1.0f; lookY8 = 2.8f + trexLift; lookZ8 = TREX8_Z;
        } else {
            camX8 = 0.0f; camY8 = 14.0f; camZ8 = 22.0f;
            lookX8 = 0.0f; lookY8 = 3.0f; lookZ8 = 5.0f;
        }

        lightPos[0] = 15; lightPos[1] = 28; lightPos[2] = 10; lightPos[3] = 1;
        lightAmb[0] = 0.35f; lightAmb[1] = 0.35f; lightAmb[2] = 0.38f; lightAmb[3] = 1;
        lightDiff[0] = 0.9f; lightDiff[1] = 0.9f; lightDiff[2] = 0.85f; lightDiff[3] = 1;
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
        glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
        gluLookAt(camX8, camY8, camZ8, lookX8, lookY8, lookZ8, 0, 1, 0);

        glDisable(GL_LIGHTING);
        for(int ix = -8; ix <= 8; ix++) {
            for(int iz = -8; iz <= 8; iz++) {
                float bx = ix * 10.0f, bz = iz * 10.0f;
                glColor3f(0.2f, (((ix + iz) % 2) == 0) ? 0.42f : 0.48f, 0.18f);
                glBegin(GL_QUADS);
                glVertex3f(bx, 0, bz); glVertex3f(bx + 10, 0, bz);
                glVertex3f(bx + 10, 0, bz + 10); glVertex3f(bx, 0, bz + 10);
                glEnd();
            }
        }
        glEnable(GL_LIGHTING);

        float p8[24][2] = {
            {-22,-8},{24,-10},{-18,20},{-38,-10},{-32,18},{-26,30},{-18,-20},
            {32,-22},{38,12},{24,-32},{30,28},{22,22},{-6,-30},{6,-36},{20,-28},{-20,6}
        };
        for(int i = 0; i < 16; i++) drawPohon(p8[i][0], p8[i][1]);

        // Foodstore NORMAL seperti di scene 1 (tidak runtuh)
        glPushMatrix(); glTranslatef(STORE_X, 0, STORE_Z); drawStore(0.0f); glPopMatrix();
        drawTerasDepanFoodShop(STORE_X, STORE_Z);

        glPushMatrix(); glTranslatef(TRICE8_X, 2.0f, TRICE8_Z); glRotatef(-90.0f, 0, 1, 0); drawTriceratops(stepTrice, 0, false, false, triceLift); glPopMatrix();
        glPushMatrix(); glTranslatef(TREX8_X, 2.0f, TREX8_Z); glRotatef(90.0f, 0, 1, 0); drawTRex(stepTrex, 0, false, false, trexNod, trexLift); glPopMatrix();

        glDisable(GL_LIGHTING); glColor3f(0.15f, 0.15f, 0.18f);
        glPushMatrix(); glShadowProjection(lightPos, planeE, planeN); glTranslatef(TRICE8_X, 2, TRICE8_Z); glRotatef(-90, 0, 1, 0); drawTriceratops(stepTrice, 0); glPopMatrix();
        glPushMatrix(); glShadowProjection(lightPos, planeE, planeN); glTranslatef(TREX8_X, 2, TREX8_Z); glRotatef(90, 0, 1, 0); drawTRex(stepTrex, 0); glPopMatrix();
        glEnable(GL_LIGHTING);

        if(t8 < 9.0f) {
            drawText2DCenter("Triceratops: Terima kasih, Trex. Sekarang telur kami aman.", 80);
            drawText2DCenter("Trex: Sama-sama. Aku akan selalu melindungi kalian.", 45);
        } else {
            drawText2DCenter("Food Store - sore hari yang damai", 35);
        }
        drawBlackOverlay(fadeAlpha);
        drawTimeframe();
        return;
    }

    if(phase == 2) {
        drawBlackOverlay(1.0f);
        drawTimeframe();
        return;
    }

    // ================= PHASE 3 (AKHIR CERITA) =================
    float st = t8 - 42.0f;
    float sunset = (st < 15.0f) ? st / 15.0f : 1.0f;
    float quetzX8 = NEST_CX, quetzY8 = 22.0f, quetzZ8 = NEST_CZ - 8.0f;
    if(st > 20.0f) {
        float ft = st - 20.0f;
        quetzY8 = 22.0f - ft * 1.1f;
        if(quetzY8 < 6.0f) quetzY8 = 6.0f;
        quetzX8 = NEST_CX + sin(ft * 0.4f) * 3.0f;
    }

    // Kamera
    if(st < 9.0f) {
        camX8 = 0; camY8 = 10; camZ8 = 35;
        lookX8 = NEST_CX; lookY8 = 2; lookZ8 = NEST_CZ;
    } else if(st < 23.0f) {
        camX8 = -25; camY8 = 5; camZ8 = 12;
        lookX8 = NEST_CX; lookY8 = 1; lookZ8 = NEST_CZ;
    } else {
        camX8 = NEST_CX + 5; camY8 = 3; camZ8 = NEST_CZ + 18;
        lookX8 = NEST_CX; lookY8 = 0.5f; lookZ8 = NEST_CZ;
    }

    // Lighting sunset
    lightPos[0] = -30.0f + 10.0f * sunset;
    lightPos[1] = 6.0f + 4.0f * (1.0f - sunset);
    lightPos[2] = 8.0f; lightPos[3] = 1;
    lightAmb[0] = 0.25f + 0.15f * sunset;
    lightAmb[1] = 0.20f + 0.08f * sunset;
    lightAmb[2] = 0.22f; lightAmb[3] = 1;
    lightDiff[0] = 0.55f + 0.45f * sunset;
    lightDiff[1] = 0.40f + 0.25f * sunset;
    lightDiff[2] = 0.25f + 0.10f * sunset;
    lightDiff[3] = 1;
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    gluLookAt(camX8, camY8, camZ8, lookX8, lookY8, lookZ8, 0, 1, 0);

    // Ground
    glDisable(GL_LIGHTING);
    for(int ix = -10; ix <= 10; ix++) {
        for(int iz = -10; iz <= 10; iz++) {
            float bx = ix * 10.0f, bz = iz * 10.0f;
            float gr = 0.35f + 0.08f * sunset;
            if(((ix + iz) % 2) == 0) gr += 0.04f;
            glColor3f(0.18f + 0.08f * sunset, gr, 0.12f);
            glBegin(GL_QUADS);
            glVertex3f(bx, 0, bz); glVertex3f(bx + 10, 0, bz);
            glVertex3f(bx + 10, 0, bz + 10); glVertex3f(bx, 0, bz + 10);
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);

    // Bukit dan telur dengan ukuran normal
    drawBukit(-18.0f, 0.0f);
    drawTelur(NEST_CX, NEST_CZ, 0.2f, 1.0f);
    drawTelur(NEST_CX - 1.5f, NEST_CZ + 1.0f, 0.15f, 0.8f);

    

    // Quetzal terbang (adegan bahagia)
    glPushMatrix();
    glTranslatef(NEST_CX, 8.0f + sin(t8) * 0.5f, NEST_CZ - 3.0f);
    glRotatef(t8 * 20.0f, 0, 1, 0);
    glTranslatef(4.0f, 0, 0);
    glRotatef(90.0f, 0, 1, 0);
    drawQuetzalcoatlus(wingAngle8, 0);
    glPopMatrix();

    // T-Rex dan Triceratops berdiri tenang
    glPushMatrix();
    glTranslatef(NEST_CX - 5.0f, 1.4f, NEST_CZ - 2.0f);
    glRotatef(45.0f, 0, 1, 0);
    float trexNod8 = sin(stepAnim * 2.0f) * 5.0f;
    drawTRex(stepAnim * 0.5f, 0, false, false, trexNod8, 0.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(NEST_CX + 5.0f, 1.4f, NEST_CZ + 2.0f);
    glRotatef(-135.0f, 0, 1, 0);
    drawTriceratops(stepAnim * 0.4f, 0, false, false, 0.0f);
    glPopMatrix();

    // Quetzal lain di kejauhan
    glPushMatrix();
    glTranslatef(quetzX8, quetzY8, quetzZ8);
    glRotatef(90.0f, 0, 1, 0);
    drawQuetzalcoatlus(wingAngle8, 0);
    glPopMatrix();
    
    
    // ================= TULISAN KREDIT AKHIR =================
    drawText2DCenter("Dan mereka hidup bahagia selamanya...", 180);
    drawText2DCenter("\"Not all who wander are lost.\"", 95);
    drawText2DCenter("\"Sometimes they're just looking for a friend.\"", 65);
    

    
    drawTimeframe();   
}

// ================= SCENE 9 (EPILOG DANAU) =================
void runScene9(float time) {
    float t9 = time - 400.0f;
    float swimAnim = t9 * 5.0f;
    
    glClearColor(0.5f, 0.75f, 0.95f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float LAKE_X = 100.0f;
    float LAKE_Z = 100.0f;

    float camX9 = LAKE_X + 0.0f;
    float camY9 = 10.0f;
    float camZ9 = LAKE_Z + 25.0f;
    float lookX9 = LAKE_X + 0.0f;
    float lookY9 = 1.0f;
    float lookZ9 = LAKE_Z + 0.0f;
    gluLookAt(camX9, camY9, camZ9, lookX9, lookY9, lookZ9, 0, 1, 0);

    GLfloat lightPos[] = { LAKE_X + 10.0f, 20.0f, LAKE_Z + 10.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.5f, 0.2f);
    glBegin(GL_QUADS);
        glVertex3f(LAKE_X - 60.0f, 0.0f, LAKE_Z - 60.0f);
        glVertex3f(LAKE_X + 60.0f, 0.0f, LAKE_Z - 60.0f);
        glVertex3f(LAKE_X + 60.0f, 0.0f, LAKE_Z + 60.0f);
        glVertex3f(LAKE_X - 60.0f, 0.0f, LAKE_Z + 60.0f);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.1f, 0.45f, 0.65f, 0.7f);
    glBegin(GL_QUADS);
        glVertex3f(LAKE_X - 25.0f, 0.05f, LAKE_Z - 25.0f);
        glVertex3f(LAKE_X + 25.0f, 0.05f, LAKE_Z - 25.0f);
        glVertex3f(LAKE_X + 25.0f, 0.05f, LAKE_Z + 25.0f);
        glVertex3f(LAKE_X - 25.0f, 0.05f, LAKE_Z + 25.0f);
    glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    glPushMatrix();
    float swimX = LAKE_X + 0.0f; 
    float swimZ = LAKE_Z - 5.0f;
    glTranslatef(0.0f, 0.4f, 0.0f); 
    drawMesosaurus(swimAnim, swimX, swimZ, 90.0f, true);
    glPopMatrix();

    drawPohon(LAKE_X - 30.0f, LAKE_Z - 10.0f);
    drawPohon(LAKE_X + 28.0f, LAKE_Z - 30.0f);
    drawPohon(LAKE_X - 28.0f, LAKE_Z + 28.0f);

    if (t9 < 4.0f) {
        drawText2DCenter("Sementara itu, jauh di sebuah danau tersembunyi...", 150);
    } 
    else if (t9 >= 4.0f && t9 < 8.0f) {
        drawText2DCenter("Mesosaurus hidup dengan damai menikmati kebebasannya.", 150);
    } 
    else {
        drawText2DCenter("THE END", 150);
        drawText2DCenter("Kelompok 8: Andiny, Yudha, Rama, Najib", 100);
    }
    drawTimeframe();
}
