SonicDeck Mobile · LAME 3.100
Android 0.2.0-beta9.2 (60) · 31 Aralık 2026
https://atmaca27.github.io/sonicdeck-mobile-privacy/lame/

Bu pakette neler var?

SonicDeck Mobile, MP3 kodlama için libmp3lame.so kütüphanesini dinamik
olarak kullanır. Bu paket, Android sürümüne karşılık gelen LAME kaynak
kodunu, değişiklikleri, derleme araçlarını ve lisansları içerir.
Uygulamayı kullanmak için bu paketi kurmanız gerekmez.

LAME projesi ve lisanslar

  https://lame.sourceforge.io/
  https://sourceforge.net/projects/lame/
  licenses/LGPL-2.0.txt       GNU Library General Public License v2
  licenses/LGPL-2.1.txt       GNU Lesser General Public License v2.1
  licenses/LAME-LICENSE.txt   LAME projesinin özgün kullanım notu

LAME © The LAME Project ve katkıda bulunanlar. Özgün kaynakta yer alan
telif bildirimleri ve her dosyanın kendi lisans şartları geçerlidir.
lame-3.100/COPYING, dağıtımla birlikte gelen lisans metnidir. Örneğin
libmp3lame/gain_analysis.c ve .h, LGPL 2.1 veya sonrasını belirtir.
LAME değişiklikleri, bu paketteki ek betikler ve indeks testi LGPL 2
veya sonraki bir sürüm kapsamında sunulur. Kütüphane garanti verilmeden
sağlanır. Ayrıntılar için lisans metinlerini okuyun.

LAME'i değiştirebilir ve değiştirdiğiniz uyumlu kütüphane ile uygulamayı
kendi kullanımınız için yeniden bağlayabilirsiniz. Bu değişikliklerdeki
hataları ayıklamak için tersine mühendislik yapabilirsiniz.

Kaynakların doğrulanması

lame-3.100/ dizinindeki kod, değişiklikler uygulanmış hâliyle hazırdır.
Özgün kaynak arşivinin adresi ve SHA-256 değeri aşağıdadır.

  https://deb.debian.org/debian/pool/main/l/lame/lame_3.100.orig.tar.gz
  ddfe36cab873794038ae2c1210557ad34857a4b6bdc515785d1da9e175b1da1e

SonicDeck Mobile, 28 Aralık 2026'da libmp3lame/psymodel.c dosyasında
maskeleme tablosu indeksinin hesaplanmasını değiştirdi. Standart log10
yolunda varsayılan FLOAT türü kullanıldığında karşılaştırmalar
libmp3lame/mask-index.h içindeki sekiz eşikle yapılır. Özgün dağıtımın
Android derlemesinde kullanılmayan testcase.wav ve testcase.mp3 örnekleri
bu kaynak paketine alınmadı. Kaynak dosyalarındaki bildirimler korundu.

Paket dizininde dosyaları ve indeks hesabını kontrol etmek için

  sha256sum -c SHA256SUMS
  cc -std=c11 -O2 changes/check-mask.c -lm -o check-mask
  ./check-mask

Yeni açılmış özgün bir kaynak ağacına aynı değişikliği uygulamak isterseniz

  bash changes/apply-mask.sh /tam/yol/ozgun/lame-3.100

Paketteki hazır ağaca yamayı tekrar uygulamayın. LIBRARIES.sha256 dosyası,
dağıtılan özgün Android kütüphanelerinin özetlerini listeler. Kendi
derlemenizin özeti derleyiciye ve değişikliklerinize göre farklı olabilir.

Android kütüphanesini derleme

Linux x86_64 üzerinde Bash, GNU Make, standart geliştirme araçları,
patchelf ve Android SDK kullanın. ANDROID_HOME değişkeni SDK dizinini
göstermelidir. Arşivi dosya izinlerini koruyarak boş bir dizine açın.
Gerekiyorsa SDK Manager ile aşağıdaki bileşenleri yükleyin.

  sdkmanager "ndk;28.2.13676358" "build-tools;35.0.0" "platform-tools"

İstediğiniz değişikliği lame-3.100/ içinde yapın ve paket dizininden çalıştırın.

  bash build-android.sh

Betik, Android API 29 için dört mimariye ait libmp3lame.so dosyalarını
out/ altında ayrı dizinlere yazar. Derleme ayarları build-android.sh ve
encoder-flags.sh içindedir. Kütüphane adını ve kullanılan genel LAME
arayüzünü koruyun. Yeni dosya yüklenirken özgün uygulamadaki yerel
bağdaştırıcı bu arayüze dinamik olarak bağlanır.

Kişisel deneme kopyası hazırlama

Özgün uygulamanın kendi edindiğiniz kopyasını kullanın. Uygulamanın
derlenmiş kodu ve bağdaştırıcısı APK içindedir. Girdi olarak bir tam APK
veya aynı kuruluma ait taban APK ile bölünmüş APK'ların tümü gerekir.
Arşiv uygulamanın kendisini içermez. AAB bu aracın girdisi değildir.

Android platform araçlarıyla bağlı deneme cihazındaki kendi kurulumunuza
ait APK yollarını görmek için aşağıdaki komutu kullanabilirsiniz.

  adb shell pm path com.sonicdeck.mobile

Çıktıdaki her yolun başındaki "package:" kısmını çıkarın. Her APK'yı
"adb pull" ile ayrı bir original/ dizinine kopyalayın. Tam APK'nız varsa
tek başına o dosyayı original/ içine koyabilirsiniz. Yalnızca bu sürüme
ait dosyaları kullanın. Python 3.9 veya üzeri ile çalıştırın.

  python3 relink.py original/*.apk

Araç özgün libmp3lame.so özetini ve yeni dosyanın mimarisini kontrol eder.
Yeni dosyayı uygun APK içine koyar, diğer parçaları da imzalanmaya hazır
kopyalar ve sonucu yeni bir unsigned/ dizinine yazar. Girdi dosyalarını
değiştirmez. Betiği yeniden çalıştırmak için ayrı bir çalışma dizini kullanın.

Kendi yerel deneme anahtarınızla tüm parçaları aynı şekilde imzalayın.
Örnek, yeni ve yalnızca size ait bir deneme anahtarı oluşturur. Mevcut bir
deneme anahtarını kullanacaksanız keytool adımını atlayıp yolu uyarlayın.
Anahtarı ve parolayı paylaşmayın.

  set -e
  tools="$ANDROID_HOME/build-tools/35.0.0"
  keytool -genkeypair -keystore personal.p12 -storetype PKCS12 -alias personal -keyalg RSA -keysize 3072 -validity 3650
  mkdir aligned signed
  for apk in unsigned/*.apk; do
    name=$(basename "$apk")
    "$tools/zipalign" -P 16 4 "$apk" "aligned/$name"
    "$tools/apksigner" sign --ks personal.p12 --out "signed/$name" "aligned/$name"
    "$tools/apksigner" verify "signed/$name"
    "$tools/zipalign" -c -P 16 4 "signed/$name"
  done

Farklı imza nedeniyle bu kopya mağaza kurulumunun üzerine yüklenemez.
Özgün kurulumu ve verilerini korumak için SonicDeck Mobile'ın kurulu
olmadığı ayrı bir deneme cihazı veya uyumlu bir emülatör kullanın.
Tek APK için "adb install signed/dosya.apk" komutunda adı uyarlayın.
Bölünmüş APK'lar için "adb install-multiple signed/*.apk" kullanın.
İlgili mimariye ve Android sürümüne uygun bir cihaz seçin.

Android belgeleri
https://developer.android.com/tools/zipalign
https://developer.android.com/tools/apksigner
https://developer.android.com/tools/adb
