# Android ARM64 port plani

Hedef cihaz: Poco X7 Pro (Android, ARM64).

## Guncel durum

SDL3 Android test uygulamasi hazir; coklu dokunma ve uygulamayi arka plandan
geri getirme durumu eklendi. Siradaki adim, son Actions APK'sini Poco X7 Pro'da
deneyip yatay tam ekran, dokunma ve arka plan/geri donus davranisini dogrulamak.

Bu depo su anda Unix benzeri masaustu sistemlerini hedefliyor. Android uygulama
projesi veya Android derleme ayari yok. Bu nedenle port, Android uygulama
kabugundan baslayip cizici ve kontrolleri telefona uyarlayan asamali bir calisma
olacak.

## Kod incelemesinden cikanlar

- Proje CMake ve Makefile ile masaustu derlemesi yapiyor. CMake, bilgisayarda
  kurulu SDL3 kutuphanesini `pkg-config` ile ariyor; Android APK olusturmuyor.
- Pencere ve girdi SDL3 kullaniyor; ancak uygulama Unix `main()` girisinden
  basliyor. Android icin SDL3 Android uygulama kabugu ve uygulama yasam dongusu
  baglantisi gerekiyor.
- Varsayilan cizici masaustu OpenGL 1.3 uyumlu baglam istiyor. Cizim kodu eski,
  sabit islevli OpenGL komutlari kullaniyor. Android'in OpenGL ES arayuzu bunun
  dogrudan yerine gecemez; cizicinin ayri olarak uyarlanmasi gerekiyor.
- Unix sistem kodu POSIX dosya islemleri, `HOME`, `dlopen` ve bazi sistem
  basliklarini kullaniyor. Android'in uygulama ici dosya alanina ve Android NDK
  derleyicisine gore duzenlenmesi gerekiyor.
- Oyun, `gamex86.so`, `Player.so` ve `Client Effects.so` gibi ayri calisma
  zamani kutuphanelerini yukluyor. Android'de bunlar da `arm64-v8a` icin
  derlenmeli ve uygulama tarafindan bulunabilmeli.
- Mevcut girdi kodu klavye/fare odakli; README'de gamepad desteginin olmadigi
  belirtiliyor. Telefonda oynanabilirlik icin dokunmatik kontroller gerekiyor.
- README, oyunun calismasi icin Heretic II v1.06 oyun verisinin gerekli oldugunu
  soyluyor. Bu depo plan geregi oyun verisi icermeyecek.

## Asamalar

### 1. Android derleme iskeleti — tamamlandi

**Yapilacak:** GitHub Actions, Android SDK/NDK ile `arm64-v8a` hedefleyen bos bir
test APK'si derlesin. Bu ilk APK oyunu icermez; yalnizca telefona kurulabilen
Android uygulamasi ve ARM64 yerel kodunu sinar. Masaustu derlemesi degismeyecek.

**Durum:** GitHub Actions ARM64 test APK'sini basariyla derledi ve artifact
olarak yayinladi. Telefona kurulum ve acilis denemesi kullanici tarafinda
bekliyor.

**Senin yapacagin:** Depodaki **Actions** sayfasinda son Android derlemesini ac,
**Artifacts** bolumunden APK arsivini indirip telefonda cikart ve APK'yi kur.
Gerekirse Android ayarlarindan bu kaynaktan uygulama kurmaya izin ver. Bilgisayar
ve Android Studio gerekmiyor.

**Tamamlanma olcutu:** ARM64 test APK'si CI'da derlenip indirilebilir artifact
olarak yayinlandi.

### 2. SDL3 Android test uygulamasi — devam ediyor

**Yapilacak:** SDL3 Android uygulama girisini kullan; tam ekran yatay pencere
acip dokunulan son konumu ekranda goster. Bu asama yalnizca SDL3/Android
entegrasyon denemesidir; oyun veya oyun verisi icermez. Uygulama dongusunu
duraklatma, devam etme ve kapatma davranislariyla birlikte sinar.

**Senin yapacagin:** Actions artifact'indaki APK'yi telefona yukleyip yatay
tam ekran acilmasini ve coklu dokunma isaretcilerini dene. Uygulamayi arka plana
alinip geri getirdiginde sol ustteki durum gostergesinin yesil kaldigini ve
dokunmanin yeniden calistigini kontrol et.

**Tamamlanma olcutu:** SDL3 uygulamasi yatay tam ekran aciliyor, dokunulan yeri
gosteriyor ve uygulama arka plana alip geri getirildiginde calismayi surduruyor.

### 3. Android sistem ve oyun dosyalari

**Yapilacak:** Unix'e bagli sistem kodunu NDK ile derlenecek sekilde ayarla.
Kayitlari ve ayarlari Android'in uygulamaya ozel alaninda tut; kullanicinin
sececegi oyun verisini bu alana kopyalamak icin guvenli bir ice aktarma yolu ekle.
Gerekli oyun kutuphanelerini de Android ARM64 icin derle ve yukleme yollarini
duzelt.

**Senin yapacagin:** Yalnizca kendi yasal oyun kopyandaki v1.06 oyun verisini
telefonundan sec. Oyun verisi depoya eklenmeyecek; benden de bu dosyalari
paylasman istenmeyecek.

**Tamamlanma olcutu:** Uygulama gerekli `Htic2-0.pak` ve `Htic2-1.pak`
dosyalarini buluyor, ayarlari kaydediyor ve ek oyun kutuphanelerini yukleyebiliyor.

### 4. Ciziciyi OpenGL ES'e uyarlama

**Yapilacak:** Masaustu OpenGL kodunu telefondaki OpenGL ES ile uyumlu hale getir.
Eski cizim komutlarini ES destekli bir cizim yoluna tasimak gerekir; yalnizca
OpenGL ayarini degistirmek yeterli degil. Ilk hedef olarak OpenGL ES 3.x dusun.

**Senin yapacagin:** Bu asamada telefonda goruntu, hiz ve isinma denemelerini yap;
bozuk goruntu varsa ekran goruntusu ve uygulama kaydini ilet.

**Tamamlanma olcutu:** Ana menu ve oyun sahnesi dogru gorunuyor; doku, saydamlik,
isik, ekran boyutu ve goruntu yakalama temel kontrolleri geciyor.

### 5. Dokunmatik kontroller ve telefon davranisi

**Yapilacak:** Ekran dugmeleri/analog cubuk ekle; dokunmayi oyun girdisine aktar.
Ekran kesikleri, farkli cozunurlukler, ses ve uygulama duraklatma durumlarini
ele al. Gamepad destegi bu asamadan sonra ayri bir iyilestirme olabilir.

**Senin yapacagin:** Telefon ekraninda yurume, bakma, saldiri ve menu
kullanimlarini dene; dugme yerlesimi ve hassasiyet hakkinda geri bildirim ver.

**Tamamlanma olcutu:** Oyun fare veya klavye olmadan oynanabiliyor ve telefon
uygulamasi arka plana alinip geri getirildiginde kayit bozulmuyor.

### 6. Paketleme ve son cihaz denemesi

**Yapilacak:** ARM64 APK'yi olustur; oyun verisi olmadan dagitilabilir sekilde
paketle. Hata kaydi, kurulum ve guncelleme davranisini kontrol et.

**Senin yapacagin:** Son APK'yi Poco X7 Pro'da kendi oyun verinle dene; acilis,
bolum yukleme, ses, kaydetme/yukleme, uzun oynama ve uygulamayi kapatip acma
sonuclarini bildir.

**Tamamlanma olcutu:** Temiz kurulumdan sonra oyun yerel veriyi buluyor ve
temel oynanis denemelerini tamamliyor.

## Is kapsaminda olmayanlar

- Heretic II oyun verisi, yamalar veya kullaniciya ait baska oyun dosyalari
  depoya eklenmeyecek.
- Android portu tamamlanmadan once masaustu Linux/macOS/BSD derlemesinin
  davranisi degistirilmeyecek; ortak kodda gerekli degisiklikler ayri test edilecek.
