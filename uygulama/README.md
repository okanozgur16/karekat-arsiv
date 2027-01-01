# KareKat

Bilgisayardaki oyunları bulur, DLSS kare üretme modunu tek tuşla kurar ve kaldırır.

**İndir:** [KareKatKurulum-4.28.exe](https://github.com/okanozgur16/karekat-arsiv/raw/main/uygulama/KareKatKurulum-4.28.exe)

Kurduktan sonra bir daha buraya gelmen gerekmez. KareKat açılışta yeni sürümüne bakar ve haber verir, Güncelle'ye basınca kurulur.

Gerekenler: Windows 10 ya da 11, NVIDIA RTX ekran kartı, 580 ya da üstü sürücü. Çevrim içi ve hile korumalı oyunlar kilitli gelir.

"Windows korudu" uyarısı çıkarsa: Ek bilgi > Yine de çalıştır. Program imzasız olduğu için çıkar.

## Neler değişti

### 4.35.8 (NVIDIA)

* Panel tuşuna basınca Mafia gibi bazı oyunlar simge durumuna iniyordu. KareKat artık panel açıkken oyunu yerinde tutuyor, oyunun ekran ayarını değiştirmen gerekmiyor.
* Oyun yine de alta inerse KareKat onu geri getirir ve panel yerine oyunun içindeki KareKat menüsünü açar.
* DirectX 11 oyunlarında OptiScaler ile gösterge yalnızca ham kareyi ve "Kapalı" yazıyordu. Artık ekrandaki kareyi ve çarpanı gösterir.
* Eski OptiScaler sürümlerinde ekrandaki kare eksik sayılabiliyordu. Düzeldi.

### 4.35.7 (NVIDIA)

* Her oyunun Genel sayfasında "Tam ekran pencereli" düğmesi var. Açınca oyunun çerçevesi ve başlık çubuğu kalkar, oyun ekranı tam kaplar. Mod kurulu olmasa da çalışır, KareKat'ın açık kalması yeterli.
* Mafia 1 ve 2 gibi DirectX 11 oyunlarında OptiScaler kuruluyken bu kendiliğinden açıktır. İstersen oyunun sayfasından kapatabilirsin.
* OptiScaler'da tam ekran yerine kenarlıksız pencere kullanma düzeltmesi artık FSR modelinde de çalışıyor.
* Oyunun kendi ayarı tam ekran ya da pencereli olabilir, değiştirmen gerekmez. Tam ekran açılan oyunu KareKat birkaç saniye içinde çerçevesize geçirir.
* FSR modelinde oyun içinden kapatılan kare üretimi, mod onarılınca ya da yenilenince kendiliğinden açılıyordu. Düzeldi.

### 4.35.6 (NVIDIA)

* Uzun takılmanın kayıtlara göre sebebi: DLSS 5 oyun yüklenirken ilk kez açılıyor ve oyunu bir kez 3-4 saniye durduruyor. Takılma kaydı artık bunu adıyla yazıyor, "sebep belli değil" demiyor.
* DLSS 5'in ya da kare üretiminin oyun içinde yeniden kurulması yüzünden olan takılmalar da kayıtta ayrı yazılıyor.
* MFG-Unlocker'da Intel'in modeliyle panelden kapatılan kare üretimi, başka bir ayar değişince kendiliğinden açılıyordu. Ham kare sınırı da kapalıyken eski çarpana göre kalıyordu. Düzeldi.
* SM86'da panelden seçilen ham kare sınırı için "Uygulandı" yazıyordu. Sınır oyun yeniden açılınca geçerli olur, artık öyle yazıyor.
* "Sorun bildir" ile giden kayıtta kare üretiminin oyuna neden bağlanamadığını gösteren satırlar artık kesilmiyor.

### 4.35.5 (NVIDIA)

* Red Dead Redemption 2 artık kendiliğinden DirectX 12'ye alınmıyor. OptiScaler Vulkan'da çalışmadığı için KareKat uyarır, "DirectX 12 yap" düğmesine basıp basmamak sana kalır.
* DirectX 12'deki Red Dead Redemption 2'de "Vulkan'a döndür" düğmesi OptiScaler kuruluyken de görünüyor.
* Siyah ekran düzeltmesi, görüntüsünü baştan tam ekran açan DirectX 11 oyunlarında eksik kalıyordu. Artık onlarda da kenarlıksız pencere kullanılıyor.
* Takılma kaydı uzun donmaları da 3-4 saniye gösteriyordu. Artık donmanın gerçekte ne kadar sürdüğünü yazıyor.

### 4.35.4 (NVIDIA)

* Mafia: Definitive Edition gibi DirectX 11 oyunlarında OptiScaler ile tam ekrana geçince görüntü siyah kalıp donabiliyordu. Artık tam ekran yerine kenarlıksız pencere kullanılıyor.
* Red Dead Redemption 2 Vulkan'dayken OptiScaler ile açılırken kapanıyordu. KareKat oyunu DirectX 12'ye alıyor, "Vulkan'a döndür" düğmesi OptiScaler kuruluyken çıkmıyor.
* Siyah ekranda donan ya da açılırken kapanan oyuna "çalıştı" yazılmıyor. Ne olduğu ve ne yapılacağı yazıyor.
* MFG-Unlocker ile çöken oyuna "bir kayda gir" yazılmıyor, oyunun çöktüğü söyleniyor.
* Takılma kaydı, modun kendi dosyasını yenilemesini "ayar değişti" sanıp takılmaya yanlış sebep yazabiliyordu, düzeltildi.

### 4.35.3 (NVIDIA)

* SM86'da üst çarpanı değiştirince ham kare sınırı eski çarpana göre kalıyordu. 2x'ten 4x'e geçince oyun seçtiğin sınırın yarısına inebiliyordu.
* MFG-Unlocker'da "Oyundan seçilsin" açıkken güncelleme, onarım ya da ayar değişikliği ham kare sınırını yanlış çarpanla hesaplayabiliyordu, düzeltildi.
* SM86'dan "Yalnızca DLSS 5"e geçince eski kare sınırı sürücüde kalıyordu, artık kalkıyor.
* Yarıda kalan bir kurulumdan sonra eski mod geri geliyor, ama sürücüdeki kare sınırı gelmiyordu. Artık o da geliyor.
* Oyun içinden kapattığın kare üretimi, menüyü KareKat'tan MFG-Unlocker'a ya da tersine çevirince açılmıyor.
* Virüs taraması bir dosyayı o an tutuyorsa sağlam mod "eksik ya da bozuk" sayılmıyor.

### 4.35.2 (NVIDIA)

* Sürücüye yazılan ham kare sınırı, oyunun EXE'si değişmişse mod kaldırıldıktan sonra da kalabiliyordu. Artık yazıldığı yerden kaldırılıyor.
* Çevrim içi bir oyun açıkken kapanan oyunun paneli ve göstergesi açık kalıyordu, düzeltildi.
* Gelişmiş bölümünden doğru EXE'yi seçince oyun hemen yeniden değerlendiriliyor. Eski EXE'ye göre verilmiş "olmaz" kararı kalmıyor.
* Steam sayfası açılamayan oyun "hile koruması yok" sayılmıyor, sonra yeniden bakılıyor.
* Epic ve GOG oyunları ek paketin adıyla görünmüyor, "Oyna" doğru oyunu açıyor.
* Denetleme artık OptiScaler'ın inen dosyalarına da bakıyor, bozuksa yeniden indiriyor.
* Oyun açıkken yapılan bir seçim uygulanamazsa ötekileri durdurmuyor.
* Oyun klasörü kilitliyken oyun içi menü seçtiğin değeri gösteriyor. SM86'da kapalı kare üretimi, çarpan seçince açılıyor.

### 4.35.1 (NVIDIA)

* Oyunun içindeki menüden ya da panelden kapattığın kare üretimi, KareKat'ta başka bir ayarı değiştirince, güncellemede ya da onarımda kendiliğinden açılıyordu. Artık kapalı kalıyor.
* Bir oyunda mod değiştirince o oyun için seçtiğin model ve çarpan da yeni moda geçiyor.
* Modun silinen dosyası, ardından bir ayar değişince unutuluyordu ve onarım istenmiyordu, düzeltildi. "Böyle kalsın" seçimi de artık unutulmuyor.
* DLSS 5: dosya değiştirirken yenisi bozuksa eldeki dosya silinmiyor. Paneldeki "Geri al" bazı ayarları geri almıyordu, düzeltildi.
* Intel modelinde panel, seçtiğin çarpan yerine eskisini gösterebiliyordu, düzeltildi.
* Ban uyarısından mod kaldırınca, yenilenmiş kare üretimi dosyası oyunda kalıyordu. Artık oyunun kendi dosyası geri geliyor. Açık olan bir oyun ötekileri kaldırmayı durdurmuyor.
* Oyun içi menüde çubuğu sürüklerken menü kapanırsa sayı takılı kalmıyor. Yarıda kesilen onarımdan sonra düğmeler kilitli kalmıyor.

### 4.35 (NVIDIA)

* Fps göstergesi, kare üretimi açıkken ekrandaki kareyi eksik sayıyor ve çarpanı yanlış yazıyordu (5x seçiliyken 3x gibi). Artık OptiScaler'ın kendi kare sayısını okuyor.
* Kare üretilmiyorsa nedeni yazıyor: oyunun kendi kare üretimi kapalı, oyun bekliyor ya da mod bu açılışta oyuna bağlanamadı. Bağlanamadıysa oyunu yeniden açman yeter. Oyunlarda henüz denenmedi.
* Ham kare sınırı AMD kartlarda ve Intel'in kare üretimi modelinde çalışmıyordu, düzeltildi. Oyunlarda henüz denenmedi.
* Gösterge "Oyunun içinde" seçiliyken "FPS ve diğerleri" ve yazı boyutu değişmiyordu, düzeltildi.
* Takılma kaydı bazı oyunlarda boş kalıyordu, düzeltildi.
* SM86: panelden seçtiğin model ve çarpan sınırı sonraki ayar değişikliğinde, onarımda ya da güncellemede eski haline dönüyordu, düzeltildi. B seçiliyken Normal görünmesi de düzeldi.
* Silinen DLSS dosyası geri konurken oyunun kendi dosyasının yedeği silinebiliyordu. Artık duruyor.
* Eski bir KareKat sürümüne geçip dönünce menü tuşu ve göstergenin yeri sıfırlanmıyor.
* "Sorun bildir": uzun kayıtlarda asıl bilgi artık kesilmiyor.

### 4.34 (NVIDIA)

* Takılma kaydı: oyunu simge durumuna alıp dönünce arkada geçen süre artık donma sayılmaz.
* SM86, OptiScaler'ın içindeyken: panelden ham sınırı, sonra çarpanı değiştirince ham sınır eski haline dönüyordu, düzeltildi. Oyunlarda henüz denenmedi.
* Panel ile oyun içi menüye aynı tuş verilemiyor. Aynı olunca tam ekranda menünün açılması bozulabiliyordu.
* Vulkan oyunlarında mod kurulurken, o oyunda çalıştığı bilinen yükleyici öne alınıyor.
* Paneli bir oyunda kapatınca oyunun içindeki fps yazısı da kapanıyor.
* Ekran kartının belleği doluyken çıkan uyarı artık her düğme için ayrı soruluyor.

### 4.33 (NVIDIA)

* Takılma kaydı: oyun takılınca saati, süresi, o anki ayarlar ve olası sebep bilgisayarında saklanır. Yalnızca "Sorun bildir" ile gönderirsen gider.
* Fps göstergesi bazı oyunlarda üretilen karelerin bir kısmını kaçırıyordu, düzeltildi. OptiScaler oyunlarında fps istersen oyunun içinde çizilir, tam ekranda kendiliğinden oraya geçer.
* DLSS 5: 8 GB kartlarda %75 olması gereken çözünürlük %100'e çıkıyordu, düzeltildi. Ekran kartının belleği doluyken açar ya da büyütürsen uyarır.
* SM86, OptiScaler'ın içindeyken çarpan oyun açıkken panelden değiştirilebilir. Yeni, oyunlarda henüz denenmedi.
* Vulkan oyunlarında MFG-Unlocker ile kare üretimi denenebilir (Red Dead Redemption 2 hikâye modu gibi). Deneysel, oyunun DLSS'i açık olmalı.
* İşlemci sıcaklığı: MSI Afterburner açıksa göstergede yazar.

### 4.32 (NVIDIA)

* Yeni fps göstergesi: MFG-Unlocker ve OptiScaler'da aynı kutu. Fps büyük, altında ham kare, çarpan, ekran kartının sıcaklığı, yükü ve belleği, işlemci yükü. Gecikme, ölçülebilen oyunlarda yazar.
* İstersen "Sadece FPS", istersen "FPS ve diğerleri": oyunun üstündeki panelden, Ayarlar'dan ve OptiScaler oyunlarında oyun içi KareKat menüsünden seçilir.
* OptiScaler'ın DLSS sürümü yazan kendi göstergesinin yerine KareKat'ınki geçiyor.
* Reflex 2 denemesi kaldırıldı, işe yaramıyordu. Oyunlara konmuş dosyaları oyun kapalıyken kendiliğinden temizlenir. Oyunların kendi Reflex ayarına dokunulmaz.

### 4.31 (NVIDIA)

* Oyun içi menünün tuşu artık MFG-Unlocker'ın kendi menüsünde de değişiyor. Oyundan çıkıp girince Backspace'e dönmüyor.
* Tuşu Ayarlar'dan bir kez seçmen yeter: OptiScaler ve MFG-Unlocker kurulu bütün oyunlara uygulanır, oyunun içinden değiştirirsen o da hatırlanır.
* Ayarlar, Destek bölümündeki "Başka sürüme geç" ile eski ve yeni KareKat sürümleri arasında geçebilirsin. Liste GitHub'dan gelir.
* Fps göstergesinde fps, ham kare ve çarpanın yanında işlemci kullanımı da yazıyor. Panelin üst satırına da eklendi.

### 4.30 (NVIDIA)

* Oyun tam ekrandayken panel tuşuna basınca oyun alta inmiyor, oyunun içindeki menü açılıyor.
* Reflex 2 sekmesi geldi (deneme): mod GitHub'dan iner ya da elle eklenir. Oyundan sonra gerçekten çalışıp çalışmadığı yazar.
* Ham kare sınırı 30'dan 60'a beşer beşer seçiliyor, istersen elle yazıyorsun.
* Oyun içi menünün tuşu Ayarlar'dan değişiyor ve oyunu yeniden açınca sıfırlanmıyor.
* Ekran kartının sıcaklığı, yükü ve belleği ile işlemci yükü oyunda gösteriliyor. Bellek dolunca haber veriliyor.
* KareKat, oyunu bir kez normal açınca doğru EXE'yi kendisi buluyor.
* 8 GB'lık kartlarda DLSS 5 ilk kurulumda %75 çözünürlükle başlıyor. G-Sync için uygun kare sınırı öneriliyor.
* DLSS güncellemesi bildirimi artık görünüp kaybolmuyor. Başka programlar yüzünden "Oyun açık" hatası çıkmıyor.
* Ayarlar, Destek bölümünden eski KareKat sürümüne dönülebiliyor.
* 4.29'daki KareKat FG ve ikinci arayüz çıkarıldı: görüntüyü bozuyor ve bazı oyunlarda çöküyordu. Kalanları kendiliğinden temizlenir.

### 4.29.2 (NVIDIA)

* Ayarlar > Destek altına çoklu sürüm geri dönüşü eklendi: 4.28, 4.27, 4.26 ve 4.29.1 sürümlerinden istediğini seçip sıfır hatayla dönebilirsin.
* Oyun içi FPS göstergesine MSI Afterburner gerektirmeyen canlı GPU sıcaklığı (°C), GPU kullanımı (%), VRAM ve CPU kullanımı (%) eklendi.
* Cloudflare SM86/mod kataloğuna hız sınırına takılmayan yedek arşiv koruması eklendi (502 hatası giderildi).
* Arka plandaki başka programların crashpad_handler süreçleri yüzünden çıkan yanlış "Oyun şu anda açık" uyarısı ve açık oyunda ham kare sınırı kaydı düzeltildi.
* KareKat FG (DirectX 11 + DirectX 12 + DLSS 5 yan yana) ve tam ekran oyun içi KareKat menüsü tüm çözünürlüklerde çalışır.
* NVIDIA Reflex 2 saf DLL entegrasyonu tek tıkla kurulum sihirbazsız çalışır ve yalnızca aktif olduğu oyunlarda oyun içi menüde görünür.

### 4.29.1 (NVIDIA)

* Tam ekran oyun içi KareKat menüsü DirectX 11, DirectX 12 ve Flip/Present1 oyunlarının tamamında, oyun küçülmeden 720p'den 4K'ya her çözünürlükte açılır.
* Yerleşik yasal KareKat FG motoruna DirectX 12 (D3D11On12) ve DLSS 5 yan yana çalışma desteği eklendi; DLSS 5 kurulu oyunlarda da kilitlenmeden doğrudan seçilir.
* NVIDIA Reflex 2 saf DLL entegrasyonu eklendi: kurulum sihirbazı çalıştırmadan tek tıkla nvngx_latewarp.dll doğrulanıp oyuna entegre edilir ve yalnızca aktif olduğu oyunlarda oyun içi menüde görünür.
* RTX 2000, 3000 ve 4000 serisi kartlarda sürücü üzerinden doğrudan DLSS modeli (J, K, L, M, F, B, C) seçimi ve Smooth Motion açma/kapatma eklendi.
* 8 GB ekran kartlarında DLSS 5 bellek taşması koruması, Arma 3 tek oyunculu (BattlEye kapalı) desteği ve RDR 2 Vulkan uyumu iyileştirildi.
* Cloudflare hızlı katalog altyapısı ve Ayarlar > Destek altına tüm 4.29 kayıtlarını temizleyerek 4.28 sürümüne sıfır hatayla geri dönme eklendi.

### 4.29 (NVIDIA)

* Tam ekran oyun içi KareKat menüsü eklendi: oyun küçülmeden, 720p'den 4K'ya her çözünürlükte açılır.
* Yasal, temiz odada geliştirilen KareKat FG kare üretimi motoru programa yerleşik eklendi (hayaletlenme önleyici ve RCAS keskinleştirme ile).
* NVIDIA Reflex 2 Frame Warp entegrasyonu eklendi: Cyberpunk 2077 ve DirectX 12 DLSS oyunlarında kare üretimiyle birlikte gecikmeyi düşürür, oyun içi menüden yönetilir.
* RTX 2000, 3000 ve 4000 serisi kartlarda sürücü üzerinden doğrudan DLSS modeli (J, K, L, M, F, B, C) seçimi ve Smooth Motion açma/kapatma eklendi.
* 8 GB ekran kartlarında DLSS 5 bellek taşması koruması, Arma 3 tek oyunculu (BattlEye kapalı) desteği ve RDR 2 Vulkan uyumu iyileştirildi.
* Cloudflare hızlı katalog altyapısı ve Ayarlar > Destek altına yeni sürüm modüllerini temizleyerek önceki sürüme geri dönme eklendi.

### 4.28

* "Sorun bildir" sayfasında o gün kaç bildirim hakkının kaldığı yazıyor. Günlük sınır 10 oldu.
* Güncellemeler artık kartına göre gelir: AMD için çıkan sürüm yalnızca AMD kullananlara, NVIDIA için çıkan yalnızca NVIDIA kullananlara haber verilir.
* Oyunun kendi DLSS dosyası silinirse KareKat haber verir, "Geri indir" ile NVIDIA'nın GitHub sayfasından geri getirir.

### 4.27

* Gönderdiğin sorunlar, KareKat'ı geliştirenlerin ekranında artık hemen görünür.
* Bulunan sebep bildirimin yanına yazılır, sorunlar daha çabuk düzelir.
* Gidenlerde değişiklik yok: yalnızca sen "Logları gönder"e basınca gider, kullanıcı adın ve klasör yolların çıkarılır.

### 4.26

* GTA V: oyun açıkken panelden seçilen DLSS 5 ve model ayarları artık bir sonraki açılışa kalmadan geçerli olur.
* Düzeltme oyuna özel değil: dosyaları böyle kilitleyen başka oyunlarda ve MFG-Unlocker tek başına kuruluyken de devreye girer.
* Böyle oyunlarda panelden seçilen çarpan ve ham kare sınırı da oyunda hemen uygulanır.

### 4.25

* Panel tuşuna artık rakamlar (0-9), * ? - , . gibi işaretler, bütün Num tuşları ve oklar da atanabilir.
* GTA V: panelde DLSS 5 ve model seçerken çıkan "dosya meşgul" uyarısı düzeltildi. Rockstar oyun açıkken dosyaları kilitliyor, KareKat artık kilitsiz bir kopyayla çalışıyor.
* RTX 20 ve 30: OptiScaler ile GTA V'in açılışta çökmesine yol açan karışık NVIDIA dosyaları düzeltildi. Kurulu oyunlarda KareKat açılınca kendiliğinden düzelir.
* Seçimler oyun kapanınca asıl ayar dosyasına işlenir, bir dahaki sefere de geçerlidir.
* Harfler yine Ctrl ya da Alt ile olur, yoksa oyunda o harf çalışmaz.

### 4.24

* Panel tuşu artık yalnızca paneli açıp kapatır. OptiScaler'ın gizli tuşları kapatıldı: Page Up fps yazısını, Page Down onun biçimini, End kare üretimini değiştiriyordu.
* Kurulu oyunlarda da kendiliğinden düzelir, oyun kapalı olsun.
* Fps göstergesi ve kare üretimi panelden açılıp kapanır. Backspace menüsü yedek olarak duruyor.

### 4.23

* GTA V: modu kaldırıp yeniden kursan da KareKat BattlEye'nin kapalı olduğunu hatırlar, OptiScaler ve DLSS 5 açılır.
* Eski oyun kayıtlarına da bakılır, oyunu yeniden açman gerekmez.
* "Unable to launch game" hatası: Epic oyunları artık doğrudan değil, Epic ya da Heroic üzerinden açılır. İkisi de yoksa KareKat söyler.
* Panelde çarpan ya da model seçerken çıkan "Kaydedilemedi" hatası düzeltildi.

### 4.22

* GTA V'te OptiScaler ve DLSS 5'in açılmaması düzeltildi: KareKat oyun yerine küçük başlatıcıyı (PlayGTAV) seçiyordu.
* BattlEye'nin kapalı olduğu son oyunun kaydından da anlaşılıyor, oyunu yeniden açman gerekmez.
* Panelin varsayılan tuşu Home oldu. Ayarlar'dan ya da panelin içindeki Panel sayfasından değiştirebilirsin.

### 4.21

* GTA V: BattlEye'yi Rockstar Games Launcher'dan kapatıp hikâye oynuyorsan OptiScaler ve DLSS 5 dahil hepsi kurulabilir. KareKat kapalı olduğunu kendisi görür.
* Hikâye oynarken KareKat artık kilitlenmiyor, panel de açılıyor. Yalnızca BattlEye çalışıyorsa kilitlenir.
* Mod kuruluyken BattlEye açılırsa hemen uyarır, oyun kapanınca modu kaldırmayı sorar.

### 4.20

* Seçtiğin çarpan oyunda ezilmiyor: OptiScaler'da "Hep 4x" seçince oyun 2x istese de 4x çalışır. Kurulu oyunlar kendiliğinden düzelir.
* Ham kare sınırı, oyun çarpanı kendisi değiştirse ya da kare üretimini kapatsa da yerinde kalır.
* Yeni: Akıcılık. Son oyunda takılmanın sebebini bulur (dolan ekran kartı belleği, yetişemeyen kart, fazla çarpan) ve tek tuşla düzeltir. Oyunun Kare üretimi sekmesinde.
* DLSS 5 çözünürlüğü seçilebiliyor: düşürünce daha az kare ve bellek yer, titretmez.
* Panel kısayolunu istediğin tuş yap: Ayarlar'dan, oyunun sayfasından ya da panelin içinden.
* Paneli tek bir oyunda ya da tamamen kapatabilirsin. Kapalıysa oyunun Genel sayfasında yazar.
* Panel daha hızlı açılır ve seçimlere hemen cevap verir. V-Sync, DLSS 5 çözünürlüğü ve önerilen ham kare eklendi.

### 4.19

* KareKat paneli: oyunun üstünde Alt+K ile açılır, hangi mod kurulu olursa olsun aynıdır. Çarpan, ham kare, modeller, DLSS 5 ve durum tek yerde.
* Paneldeki seçimler MFG-Unlocker ve OptiScaler'da oyundan çıkmadan geçerli olur, geri alınabilir.
* Fps göstergesi: ekrandaki kare, ham kare, çarpan ve gecikme. Panelden açılır.
* Ayarlar'da oyun içi arayüz seçimi: KareKat paneli, Backspace menüsü ya da MFG-Unlocker menüsü.
* SM86: "Hep 4x" seçilince oyun 2x istese bile 4x çalışır.
* Ham kare sınırı artık SM86'da da var. MFG-Unlocker'ın kendi sınırı tutmayan oyunlarda da çalışır.

### 4.18

* RTX 20 ve 30: NVIDIA'nın kare üretimi OptiScaler'da artık başlıyor. Kareyi oyunun kendi DLSS Kare Üretimi yapıyor, KareKat yalnızca kilidini açıyor.
* Kurulu oyunlar kendiliğinden bu yola geçer, yeniden kurman gerekmez.
* RTX 40: NVIDIA'nın kare üretimi başlamazsa KareKat önce bu yolu dener.
* Oyun içi menü: kare üretiminin gerçekten çalışıp çalışmadığı yazıyor, çarpan oyun açıkken değişiyor.
* Oyun içi menü: kare üretimi modelinin A, B, C seçimi oyundan çıkmadan geçerli oluyor.
* DLSS 5 model adları düzeltildi: A Nötr, B Zengin, C Yumuşak.

### 4.17

* AMD desteği geldi: RX 6000, 7000 ve 9000 kartlarda OptiScaler ile kare üretimi
* KareKat kendiliğinden güncellenmiyor, yalnızca ekranda haber veriyor
* Seçtiğin mod sürümü kurulu bütün oyunlara geçiyor ve denetleniyor, açık oyun kapanınca geçiyor
* Mod sürümlerinin yenilikleri Türkçe: güncelleme uyarısında, eski sürümlerde ve yeni çıkanlarda
* Bilerek seçtiğin eski sürüm yenisiyle değiştirilmiyor
* Kare üretimi başlamayan oyunu KareKat kendisi düzeltiyor
* RTX 20 ve 30: OptiScaler'da kare üretimi "açık" görünüp başlamıyordu, düzeltildi. Yine olmazsa SM86'ya geçiyor
* DLSS 5'in titreme yapabilen ayarları kurulu oyunlarda da düzeltiliyor
* DLSS 5 artık sabit çözünürlükte çalışıyor, RTX 40 ve üstünde her karede

### 4.16

* "Sorun bildir" açıldı: loglar tek tuşla kendiliğinden gidiyor
* Yeni sürüm uyarısı artık OptiScaler için de çıkıyor
* DLSS 5'e Titremeyi azalt seçeneği geldi, oyun içi menüde de var
* OptiScaler'da da eski sürüme dönebilirsin: Mod sürümleri > OptiScaler
* MFG-Unlocker'ı güncelleyince ya da eskiye dönünce OptiScaler'lı oyunlar değişmiyordu, düzeltildi
* Kare üretimi başlamadığı halde "çalıştı" yazabiliyordu, artık nedenini yazıyor
* MFG-Unlocker 1.8.2 ve ona uygun yeni OptiScaler eklendi
* Yeni OptiScaler KareKat'a tam uymuyorsa geçmeden önce söyleniyor

### 4.15

* DLSS'i olmayan oyunlarda (Odyssey gibi) DLSS 5 açık görünüp çalışmıyordu, düzeltildi
* Kurulu oyunları KareKat açılışta kendisi düzeltiyor, yeniden kurman gerekmiyor
* Oyun içi KareKat menüsü DLSS 5'in gerçekten çalışıp çalışmadığını ve nedenini yazıyor
* Sol menüye Sorun bildir geldi

### 4.14

* Oyun içi KareKat menüsü geldi: Backspace'e basınca Türkçe sayfa açılıyor (OptiScaler kurulu oyunlarda)
* Çarpan, kare üretimini kapatma, ham kare sınırı, DLSS modeli ve DLSS 5 ayarları oyundan çıkmadan değişiyor
* Oyunda yaptığın seçimler kendiliğinden kaydediliyor, KareKat da aynısını gösteriyor
* Menüdeki Kayıtları sakla düğmesi oyunun günlüklerini KareKat'a kopyalıyor
* OptiScaler kurulu oyunlarına menüyü KareKat kendisi ekliyor, yeniden kurman gerekmiyor

### 4.13

* DLSS'i olmayan oyunlarda OptiScaler'ın "No DLSSG Support" hatası düzeltildi, gri kalan oyunlarda yeniden seçilebiliyor
* MFG-Unlocker menüsünün açılamadığı oyunlar baştan tanınıyor: orada OptiScaler öneriliyor, menü Backspace ile geliyor
* Menüsüz "yalnızca DLSS 5" kurulumuna "Menü ve kare üretimi ekle" düğmesi geldi
* Vulkan ile açılan ama DirectX 12'ye geçebilen oyunlarda da OptiScaler var, Red Dead Redemption 2'yi KareKat kendisi geçiriyor
* Ham kare sınırı MFG-Unlocker menüsü seçiliyken de aynı şekilde tutuyor
* Smooth Motion açıkken DLSS 5'in oyunu kapatmasına karşı uyarı
* Sol menüye Yenilikler geldi: sürüme basınca neyin değiştiğini görürsün

### 4.12

* Ham kare sınırı düzeltildi: 60 seçince çarpan ne olursa olsun oyun 60 kare çiziyor, kare üretimi kapalıyken de
* Sınır koyduğun OptiScaler'lı oyunlar kendiliğinden düzeliyor
* OptiScaler ile hiç açılmayan oyunda KareKat MFG-Unlocker'ı öneriyor

### 4.11

* Menüsü açılmayan oyun ilk kısa açılışta anlaşılıyor, sonraki açılışta OptiScaler'ın menüsü geliyor
* Assassin's Creed Mirage'da menü baştan doğru kuruluyor
* OptiScaler yapımcının sayfasından kalkarsa yedekten iniyor

### 4.10

* Yeni: ham kare sınırı. Oyunun gerçek karesini 30-90 arasında sabitle, kare üretimi katlasın (60, 2x'te 120)
* Çarpan son bıraktığın yerde kalıyor: 4x bıraktıysan oyun 4x açılıyor
* Oyun içi menü her oyunda açılıyor: MFG-Unlocker'ın menüsü açılamıyorsa KareKat OptiScaler'ınkine geçiyor
* Ayarlar'a oyun içi menü seçimi geldi
* Assassin's Creed Odyssey gibi oyunlara OptiScaler'ın uyumlu hali kuruluyor (denemelik)
* OptiScaler inik olduğu halde "Henüz inmedi" yazması düzeltildi

### 4.9

* OptiScaler'da MFG-Unlocker'ın sade menüsü artık çarpanı da değiştiriyor: kaç x, model ve DLSS 5 tek yerde
* Çarpana "Oyundan seçilsin" eklendi ve önerilen o: 2x'te takılı kalmaz, oyunda 6x'e kadar değişir
* Intel ve AMD seçilince OptiScaler'ın kendi menüsü açılıyor
* Assassin's Creed Odyssey'de "Unable to create a DX11 D3D Device" hatası: bu oyuna artık OptiScaler kurulmuyor, MFG-Unlocker öneriliyor
* OptiScaler ile açılmayan başka oyunları da KareKat kendisi anlıyor
* OptiScaler'ın menüsünden Intel'in modeline geçilince KareKat artık NVIDIA değil Intel yazıyor

### 4.8

* Kare üretimi olmayan oyunlarda SM86 da seçilebiliyor (deneysel, OptiScaler'ın içine kurulur)
* Ayarlarda "Hep SM86" seçiliyse artık bu oyunlarda da SM86 kuruluyor
* OptiScaler'da oyun içi menüyü seçebiliyorsun: OptiScaler ya da MFG-Unlocker'ın sade menüsü
* OptiScaler'ın menüsü sadeleşti, ilk sayfada yalnızca gereken ayarlar var
* SM86'da oyun içi menü olmadığı ve DLSS 5 ile birlikte çalışmadığı artık yazıyor
* "Güncellemeleri denetle" yeni sürümü beklemeden görüyor

### 4.7

* Kare üretimi ve DLSS 5 her oyunda aynı: ayrı ayrı kurulur, ayrı ayrı kaldırılır
* DLSS'i olmayan oyuna da yalnızca DLSS 5 kurulabiliyor
* OptiScaler artık NVIDIA'nın kendi kare üretimiyle çalışıyor: DLSS Normal, Hafif, B
* OptiScaler, DLSS'i olmayan oyunlarda da kurulabiliyor ve oyun içinde kendi menüsü var
* OptiScaler'da hep MFG-Unlocker çalışır, SM86 çalışmaz
* OptiScaler seçince kareyi hangisinin üreteceğini seçiyorsun: NVIDIA, Intel ya da AMD, 6x'e kadar
* "Can't init DLSSG Output, missing the streamline folder" hatası giderildi, eski kurulum kendisi düzelir
* OptiScaler ile son oyundaki kare sayısı da görünüyor
* Mod sürümleri sayfasına OptiScaler için İndir düğmesi eklendi
* DLSS 5 kuruluyken SM86 seçilemiyor, yanlış mod kurulmuyor

### 4.6

* Kare üretimi sekmesinde hangi modun kurulacağını ve hangi modelin çalışacağını sen seçiyorsun
* Yeni mod: OptiScaler. MFG-Unlocker'ın ulaşamadığı oyunlarda da denenebiliyor
* RTX 20 ve 30: kendi kare üretimi olmayan oyunda "desteklenmiyor" diyen NVIDIA kare üretimi için eksik dosya konuyor
* Yeni kare üretimi modelleri: DLSS B, Intel XeFG, AMD FSR
* DLSS modeli (J, K, L, M) DLSS sekmesinden seçiliyor
* Oyunda hangi modun kurulu olduğu yazıyor
* Ayarlar'dan "hep bu mod kurulsun" diyebiliyorsun
* DLSS 5 düğmeleri netleşti: "DLSS 5'i kur" ve "Yalnızca DLSS 5'i kur"

### 4.5

* Her oyunda aynı sekmeler var: Genel, Kare üretimi, DLSS, DLSS 5, Gelişmiş
* Genel sekmesinde o oyunda neyin olduğu, neyin denenebildiği yazıyor
* Modun giremediği oyunda modsuz yol gösteriliyor: NVIDIA Smooth Motion
* DLSS'i olmayan oyunda DLSS 5, kare üretimiyle birlikte denenebiliyor
* Bir oyunda çalışan mod kaldırılınca sonucu unutulmuyor
* Backspace menüsü açılmayan oyunda artık menüyü açman istenmiyor
* Son oyundaki kare sayısı modun kendi ölçümünden geliyor

### 4.4.1

* Listede Oyna'ya basınca oyunun sayfası boşuna açılmıyor
* "Sorun var mı?" denetimi her zaman güncel sonucu gösteriyor
* 4.4: Yazılar kısaldı, oyun sayfası ve Ayarlar sekmelere ayrıldı
* 4.4: Sayfalar ve düğmeler daha hızlı tepki veriyor
* 4.3: Silinen ya da bozulan mod dosyası kendiliğinden geri konuyor

### 4.4

* Yazılar kısaldı, ayrıntılar başlığın yanındaki simgeye basınca açılıyor
* Oyun sayfası ve Ayarlar sekmelere ayrıldı
* Sayfalar ve düğmeler daha hızlı tepki veriyor, animasyonlar duruyor
* RTX 20 ve 30'da önerilen kare üretimi modeli işaretlendi
* Kurulumu yarıda bırakınca düğmelerin kapalı kalması düzeltildi

### 4.3.1

* KareKat kaldırılırken yenilenen DLSS dosyaları da oyunların kendi haline dönüyor
* Oyun kapanırken ayar kaydının ender de olsa hata vermesi düzeltildi
* Saklanan DLSS 5 dosyasının bilgisi bozulursa dosyayı yeniden göstermen gerekmiyor
* 4.3: Modun dosyası silinir ya da bozulursa KareKat geri koyuyor, ayarların kalıyor
* 4.3: Mod bütünüyle silinmişse haber veriyor, tek düğmeyle geri geliyor
* 4.3: Ayarlar'a "Sorun var mı?" denetimi eklendi
* 4.3: Virüs programı modu silince çalışan ayarın boşuna değiştirilmesi düzeltildi
* 4.3: Ayar dosyası bozulursa ayarların yedekten geri geliyor

### 4.3

* Modun dosyası silinir ya da bozulursa KareKat fark edip geri koyuyor, ayarların kalıyor
* Mod bütünüyle silinmişse haber veriyor, tek düğmeyle eski ayarlarıyla geri geliyor
* Oyna'ya basınca mod eksikse oyun açılmadan önce onarılıyor
* Ayarlar'a "Sorun var mı?" denetimi eklendi: kartın, KareKat ve kurulu modlar tek tek bakılıyor
* Virüs programı modu silince çalışan yükleyicinin boşuna değiştirilmesi düzeltildi
* Ayar dosyası bozulursa ayarların artık yedekten geri geliyor
* Güncelleme yarıda kalırsa KareKat artık silinmiyor, eski sürüm yerinde kalıyor
* Başka diske taşınan oyun hem yeni hem silinmiş diye gösterilmiyor
* Yarıda kalan kurulum kendiliğinden toparlanıyor

### 4.2

* Görüntü modeline üçüncü seçenek geldi: NVIDIA'daki ayarları kullan
* NVIDIA App'te seçtiğin kare üretimi, Super Resolution ve ışın yeniden yapılandırma modeli oyunun sayfasında yazıyor
* A, B, C, J, K, L, M, D, E, F modellerinin ne olduğu ve farkları açıklandı
* Kare üretimi olmayan ama DLSS'i olan oyunlara yalnızca DLSS 5 kurulabiliyor
* Yalnızca DLSS 5 kurulu oyuna sonradan kare üretimi eklenebiliyor, tersi de oluyor
* Çevrim içi ve hile korumalı oyunlarda DLSS 5 hiç önerilmiyor
* Denenebilir oyunlarda tek kişilik mi, çevrim içi modu var mı yazıyor
* Normal seçiliyken NVIDIA App'teki model çalışıyormuş gibi yazması düzeltildi

### 4.1

* DLSS 5 dosyasını artık KareKat arıyor: oyun klasörleri, İndirilenler, Masaüstü, Belgeler
* Birden çok DLSS 5 sürümü saklanıyor, ekran kartına uygun olanı kendisi seçiyor
* Hangi DLSS 5 dosyasının kullanılacağı oyun oyun değiştirilebiliyor
* Dosyanın durduğu klasörü seçmen yeterli, içindeki DLL ve arşivlerden doğru olanı kendisi ayırıyor
* DLSS 5 dosyası .dll, .zip, .7z ya da .rar olarak pencereye sürüklenebiliyor
* DLSS 5'e ince ayar eklendi: yoğunluk, model, ayrıntı, ışık ve ton, yüz ve ten
* Dosyanın NVIDIA imzalı mı, sonradan değiştirilmiş mi olduğu yazıyor

### 4.0

* AION 2'nin kurulabilir görünmesi düzeltildi
* Çevrim içi ve hile korumalı oyunlar artık kendiliğinden tanınıyor, sonradan çıkanlar da
* Kilitli oyunlara uyarılı "Yine de kur" düğmesi eklendi
* Oyunu açarken bir engel varsa önce uyarıyor: DirectX, Vulkan, Smooth Motion, çevrim içi bölüm
* DLSS modeline güncelleme gelince haber veriyor, istersen güncelliyor ve geri alabiliyor
* Oyunda seçili DLSS modeli oyunun sayfasında yazıyor
* X'e basınca ve küçültünce ne olacağı Ayarlar'dan seçiliyor
* Mağazasız oyunların adları düzgün görünüyor

### 3.6

* Odyssey'de mod çalıştığı halde çalışmadı yazması düzeltildi
* Menüsü açılmayan oyunlarda çarpan artık KareKat'tan seçiliyor
* Smooth Motion çakışması tanınıyor, ne yapacağın yazıyor
* Çalışma ihtimali olan her oyun Denenebilir'e alındı
* Çalışmayan oyunun nedeni yazıyor, mod güncellenince yeniden denenebilir oluyor
* KareKat açılışta kendini güncelliyor
* DLSS 5 bölümü eklendi
* Red Dead Redemption 2'yi DirectX 12'ye geçirme düğmesi eklendi

### 3.5

* Red Dead Redemption 2 ve Odyssey gibi oyunların yanlışlıkla elenmesi düzeltildi
* Elenen oyunda nedeni yazıyor, "Yine de dene" düğmesi eklendi

### 3.4

* Kaydırma ve geçişler ekranın yenileme hızında çalışıyor
* Çalışan modun "çalışmadı" görünmesi düzeltildi (Bannerlord)
* Sayfaların geç açılması düzeltildi

## OptiScaler hakkında

OptiScaler, yapımcılarının GPL-3.0 lisanslı programıdır: https://github.com/optiscaler/OptiScaler. DirectX 11.0 isteyen bazı oyunlarda (Assassin's Creed Odyssey) KareKat, bilgisayardaki OptiScaler.dll'in bir kopyasında iki atlamayı değiştirir: `D3D_FEATURE_LEVEL_11_0` isteğini 11.1'e yükselten adım çalışmaz (`hkD3D11CreateDevice`, `hkD3D11CreateDeviceAndSwapChain`). Bu, OptiScaler'ın kendi `SkipD3D11FeatureLevelElevation` seçeneğiyle aynı iştir.

Ham kare sınırı seçilen oyunlarda kurulan kopyada dört yer daha değişir: `FrameLimit::sleep` sınırı üretilen kare sayısıyla çarpmaz, `ReflexHooks::update` ve `InputCommon::update` sınırı sürücüye vermez, `FGHooks` oyunun her karesinde bu beklemeyi çalıştırır. Yazarların dosyaları depoda değiştirilmeden durur.

DLSS'i olmayan oyunlara konan kopyada bir çağrı daha değişir: OptiScaler'ın eklenti DLSS'i, iç gövde yerine dışa açık `NVSDK_NGX_D3D12_EvaluateFeature` girişinden çalışır. Böylece MFG-Unlocker çağrıyı görür ve DLSS 5 bu oyunlarda da başlar.

NVIDIA kartta bu kopyalarda bir karşılaştırma yedi yerde değişir: `FGHooks::UseBorderless`, OptiScaler'ın kendi `[XeFG] ForceBorderless` ayarı açıkken tam ekranı kenarlıksız pencereyle açma işini yalnızca Intel'in modelinde değil, NVIDIA'nınkinde ve FSR'da da yapar. Aynı koşul görüntüyü açan altı yerde de (`DxgiFactoryHooks`, `DxgiFactoryWrappedCalls`) bu modelleri kapsar. DirectX 11 oyunlarında tam ekrana geçince görüntünün siyah kalmaması ve oyunun sayfasındaki "Tam ekran pencereli" seçeneği içindir. AMD kartta yalnızca bu seçenek açılınca yapılır.

Oyun içi KareKat menüsü ayrı bir eklentidir (`KareKat.asi`), OptiScaler'ın eklenti arayüzünü (`optiscaler_plugin.h`, MIT) kullanır. Kaynağı `uygulama/menu/Menu.cpp`. Çarpanı, kare sınırını ve DLSS modelini OptiScaler'ın bellekteki ayarlarından değiştirir. Derlemek için: `zig c++ -target x86_64-windows-gnu -O2 -s -shared -fno-exceptions -fno-rtti -o KareKat.asi Menu.cpp`
