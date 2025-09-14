
#include "Display_ST7789.h"
#include "LVGL_Driver.h"
#include "ui.h"

// // // int currentOption = 0; // 0,1,2
// // // int lastOption = 0;
// // // int screen = 0;

// // // void setup()
// // // {       
  
// // //   Serial.begin(115200);
// // //   LCD_Init();
// // //   Lvgl_Init(); 

// // //   ui_init();  
// // //   // lv_demo_widgets();               
// // //   // lv_demo_benchmark();          
// // //   // lv_demo_keypad_encoder();     
// // //   // lv_demo_music();  
// // //   // lv_demo_stress();   
// // //   //lv_timer_handler();
  
// // //   Serial.println("Sistema iniciado");
// // // }

// // // void loop()
// // // {
// // //   Timer_Loop();
// // //   delay(5);
  
// // //   // delay(5);
// // //   if (screen == 0) {
// // //     lv_disp_load_scr(ui_Screen2);
// // //     screen++;
// // //   }

// // //   delay(1000);
// // //   currentOption++;

// // //   if (currentOption > 2) currentOption = 0;
  
// // //   if (currentOption != lastOption) {
// // //     lastOption = currentOption;

// // //     // Atualiza roller na interface

// // //     lv_roller_set_selected(ui_Roller1, currentOption, LV_ANIM_OFF);
// // //   }

// // //   int idx = lv_roller_get_selected(ui_Roller1);
// // //   Serial.println(idx);
// // // }

// // // ESP32-C6 + Arduino IDE
// // // Geração de mnemônico BIP-39 (24 palavras) + seed + criptografia AES-GCM + armazenamento em NVS.
// // // Requer mbedTLS (já vem com Arduino-ESP32) e Preferences.

// // #include <Arduino.h>
// // #include <Preferences.h>
// // #include <esp_system.h>     // esp_random, ESP.getEfuseMac()
// // #include <mbedtls/sha256.h>
// // #include <mbedtls/md.h>
// // #include <mbedtls/gcm.h>
// // #include <mbedtls/pkcs5.h>  // PBKDF2

// // // ========================= CONFIGURAÇÕES =========================

// // // Defina seu PIN (NÃO deixe em branco em produção; ideal pedir do usuário e não fixar no código)
// // #define USER_PIN "PIN-COLOQUE-AQUI-UMA-SENHA-FORTE"

// // // Evita imprimir mnemônico/semente no Serial.
// // #define SAFE_NO_SERIAL_LEAK 1

// // // Namespace e chaves NVS
// // static const char* NVS_NS   = "wallet";
// // static const char* NVS_MN   = "mn_gcm";   // ciphertext do mnemonic
// // static const char* NVS_IV   = "mn_iv";    // IV GCM
// // static const char* NVS_TAG  = "mn_tag";   // TAG GCM
// // static const char* NVS_SEED = "sd_gcm";   // (opcional) ciphertext da seed
// // static const char* NVS_IVS  = "sd_iv";
// // static const char* NVS_TAGS = "sd_tag";

// // // ========================= WORDLIST BIP-39 =======================
// // // ⚠️ COLE AQUI A WORDLIST OFICIAL DO BIP-39 (INGLÊS), 2048 ENTRADAS.
// // // Exemplo de formato (APENAS exemplo com 8 palavras; SUBSTITUA por 2048 reais):
// // // const char* bip39_wordlist[2048] = {
// // //   "abandon","ability","able","about","above","absent","absorb","abstract", ... (até 2048)
// // // };
// // extern const char* bip39_wordlist[2048]; // <- Troque este extern colocando a definição real acima.

// // // ========================= UTILS CRIPTO ==========================

// // static void sha256(const uint8_t* in, size_t in_len, uint8_t out32[32]) {
// //   mbedtls_sha256_context ctx;
// //   mbedtls_sha256_init(&ctx);
// //   mbedtls_sha256_starts_ret(&ctx, 0); // 0 = SHA-256
// //   mbedtls_sha256_update_ret(&ctx, in, in_len);
// //   mbedtls_sha256_finish_ret(&ctx, out32);
// //   mbedtls_sha256_free(&ctx);
// // }

// // // HKDF-SHA256 (RFC5869) simples: key = HKDF( salt, ikm, info, L=32 )
// // static bool hkdf_sha256(const uint8_t* salt, size_t salt_len,
// //                         const uint8_t* ikm,  size_t ikm_len,
// //                         const uint8_t* info, size_t info_len,
// //                         uint8_t* okm, size_t okm_len) {
// //   const mbedtls_md_info_t* md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
// //   if (!md) return false;

// //   // Extract: PRK = HMAC(salt, IKM)
// //   uint8_t prk[32];
// //   if (mbedtls_md_hmac(md, salt, salt_len, ikm, ikm_len, prk) != 0) return false;

// //   // Expand
// //   uint8_t t[32];
// //   size_t t_len = 0;
// //   uint8_t counter = 1;
// //   size_t pos = 0;

// //   while (pos < okm_len) {
// //     mbedtls_md_context_t ctx;
// //     mbedtls_md_init(&ctx);
// //     if (mbedtls_md_setup(&ctx, md, 1) != 0) { mbedtls_md_free(&ctx); return false; }
// //     mbedtls_md_hmac_starts(&ctx, prk, sizeof(prk));
// //     if (t_len > 0) mbedtls_md_hmac_update(&ctx, t, t_len);
// //     if (info && info_len > 0) mbedtls_md_hmac_update(&ctx, info, info_len);
// //     mbedtls_md_hmac_update(&ctx, &counter, 1);
// //     mbedtls_md_hmac_finish(&ctx, t);
// //     mbedtls_md_free(&ctx);

// //     size_t to_copy = min((size_t)32, okm_len - pos);
// //     memcpy(okm + pos, t, to_copy);
// //     pos += to_copy;
// //     t_len = 32;
// //     counter++;
// //   }
// //   memset(t, 0, sizeof(t));
// //   memset(prk, 0, sizeof(prk));
// //   return true;
// // }

// // // AES-GCM 256
// // static bool aes_gcm_encrypt(const uint8_t key[32],
// //                             const uint8_t* plaintext, size_t pt_len,
// //                             const uint8_t* aad, size_t aad_len,
// //                             const uint8_t iv[12],
// //                             uint8_t* ciphertext,
// //                             uint8_t tag[16]) {
// //   mbedtls_gcm_context gcm;
// //   mbedtls_gcm_init(&gcm);
// //   int rc = mbedtls_gcm_setkey(&gcm, MBEDTLS_CIPHER_ID_AES, key, 256);
// //   if (rc != 0) { mbedtls_gcm_free(&gcm); return false; }
// //   rc = mbedtls_gcm_crypt_and_tag(&gcm, MBEDTLS_GCM_ENCRYPT,
// //                                  pt_len, iv, 12,
// //                                  aad, aad_len,
// //                                  plaintext, ciphertext,
// //                                  16, tag);
// //   mbedtls_gcm_free(&gcm);
// //   return rc == 0;
// // }

// // static bool aes_gcm_decrypt(const uint8_t key[32],
// //                             const uint8_t* ciphertext, size_t ct_len,
// //                             const uint8_t* aad, size_t aad_len,
// //                             const uint8_t iv[12],
// //                             const uint8_t tag[16],
// //                             uint8_t* plaintext_out) {
// //   mbedtls_gcm_context gcm;
// //   mbedtls_gcm_init(&gcm);
// //   int rc = mbedtls_gcm_setkey(&gcm, MBEDTLS_CIPHER_ID_AES, key, 256);
// //   if (rc != 0) { mbedtls_gcm_free(&gcm); return false; }
// //   rc = mbedtls_gcm_auth_decrypt(&gcm, ct_len, iv, 12, aad, aad_len,
// //                                 tag, 16, ciphertext, plaintext_out);
// //   mbedtls_gcm_free(&gcm);
// //   return rc == 0;
// // }

// // // PBKDF2-HMAC-SHA512 (BIP-39 seed)
// // static bool pbkdf2_hmac_sha512(const uint8_t* password, size_t pw_len,
// //                                const uint8_t* salt, size_t salt_len,
// //                                uint32_t iters,
// //                                uint8_t* out, size_t out_len) {
// //   const mbedtls_md_info_t* md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA512);
// //   if (!md) return false;
// //   int rc = mbedtls_pkcs5_pbkdf2_hmac(md, password, pw_len, salt, salt_len, iters, out_len, out);
// //   return rc == 0;
// // }

// // // ====================== BIP-39: 24 PALAVRAS ======================

// // // Preenche 32 bytes de entropia usando o TRNG do chip
// // static void fill_entropy_256(uint8_t e[32]) {
// //   for (int i = 0; i < 32; i += 4) {
// //     uint32_t r = esp_random();
// //     memcpy(e + i, &r, 4);
// //   }
// // }

// // // Converte entropia (32B) + checksum (1 byte) em 24 índices de 11 bits
// // static void entropy_to_indices_24(const uint8_t e[32], uint16_t out_idx[24]) {
// //   // Checksum: SHA-256(entropy) -> 1 byte (8 bits) extra
// //   uint8_t h[32];
// //   sha256(e, 32, h);
// //   // Monta buffer de 264 bits: 256 (entropia) + 8 (checksum)
// //   uint8_t bits[33]; // 32 + 1
// //   memcpy(bits, e, 32);
// //   bits[32] = h[0]; // primeiros 8 bits do hash

// //   // Ler 24 grupos de 11 bits (264 / 11 = 24)
// //   uint32_t bitpos = 0;
// //   for (int i = 0; i < 24; ++i) {
// //     // Extrai 11 bits a partir de bitpos
// //     uint32_t acc = 0;
// //     for (int b = 0; b < 11; ++b) {
// //       uint32_t byteIndex = (bitpos + b) >> 3;
// //       uint32_t bitIndex  = 7 - ((bitpos + b) & 7);
// //       uint8_t  bit = (bits[byteIndex] >> bitIndex) & 1;
// //       acc = (acc << 1) | bit;
// //     }
// //     out_idx[i] = (uint16_t)acc; // 0..2047
// //     bitpos += 11;
// //   }
// //   memset(h, 0, sizeof(h));
// //   memset(bits, 0, sizeof(bits));
// // }

// // // Monta o mnemônico em UTF-8 separado por espaços
// // static bool indices_to_mnemonic(const uint16_t idx[24], String &out) {
// //   // Verifica se a wordlist está disponível (simples sanity check)
// //   if (!bip39_wordlist || !bip39_wordlist[0] || !bip39_wordlist[2047]) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Wordlist BIP-39 ausente! Cole a lista oficial no código.");
// // #endif
// //     return false;
// //   }

// //   out.reserve(24 * 8); // heurística
// //   for (int i = 0; i < 24; ++i) {
// //     uint16_t w = idx[i];
// //     if (w > 2047) return false;
// //     out += bip39_wordlist[w];
// //     if (i < 23) out += ' ';
// //   }
// //   return true;
// // }

// // // (Opcional) Deriva a seed BIP-39: PBKDF2-HMAC-SHA512(mnemonic, salt="mnemonic"+passphrase, 2048 iters, 64 bytes)
// // static bool mnemonic_to_seed(const String &mnemonic, const String &passphrase, uint8_t out64[64]) {
// //   String salt = String("mnemonic") + passphrase;
// //   return pbkdf2_hmac_sha512((const uint8_t*)mnemonic.c_str(), mnemonic.length(),
// //                             (const uint8_t*)salt.c_str(),     salt.length(),
// //                             2048, out64, 64);
// // }

// // // ====================== CHAVE & ARMAZENAMENTO ====================

// // // Deriva chave de criptografia (32 bytes) de: (Efuse MAC || USER_PIN) via HKDF
// // static bool derive_storage_key(uint8_t key_out[32]) {
// //   uint64_t mac = ESP.getEfuseMac(); // ID único do chip
// //   uint8_t ikm[16];
// //   memcpy(ikm, &mac, sizeof(mac));
// //   // Completa IKM com hash do PIN para aumentar entropia
// //   uint8_t pin_hash[32];
// //   sha256((const uint8_t*)USER_PIN, strlen(USER_PIN), pin_hash);
// //   memcpy(ikm + 8, pin_hash, 8); // usa 8 bytes do hash (para 16B de IKM total)

// //   const uint8_t salt[] = "esp32c6-bip39-salt";
// //   const uint8_t info[] = "aes-gcm-storage-key";
// //   bool ok = hkdf_sha256(salt, sizeof(salt)-1, ikm, sizeof(ikm), info, sizeof(info)-1, key_out, 32);

// //   memset(pin_hash, 0, sizeof(pin_hash));
// //   memset(ikm, 0, sizeof(ikm));
// //   return ok;
// // }

// // // Gera IV aleatório (12B) para GCM
// // static void gen_iv(uint8_t iv[12]) {
// //   for (int i = 0; i < 12; i += 4) {
// //     uint32_t r = esp_random();
// //     memcpy(iv + i, &r, 4);
// //   }
// // }

// // static bool nvs_put_blob(Preferences &pref, const char* key, const void* data, size_t len) {
// //   size_t w = pref.putBytes(key, data, len);
// //   return w == len;
// // }

// // static bool nvs_get_blob(Preferences &pref, const char* key, std::unique_ptr<uint8_t[]>& buf, size_t &len_out) {
// //   size_t len = pref.getBytesLength(key);
// //   if (len == 0) return false;
// //   buf.reset(new uint8_t[len]);
// //   size_t r = pref.getBytes(key, buf.get(), len);
// //   if (r != len) return false;
// //   len_out = len;
// //   return true;
// // }

// // // ====================== DEMONSTRAÇÃO END-TO-END ==================

// // static bool create_and_store_wallet() {
// //   // 1) Entropia 256 bits
// //   uint8_t entropy[32];
// //   fill_entropy_256(entropy);

// //   // 2) Entropia -> 24 índices
// //   uint16_t idx[24];
// //   entropy_to_indices_24(entropy, idx);
// //   memset(entropy, 0, sizeof(entropy)); // limpa entropia da RAM

// //   // 3) Índices -> mnemônico (24 palavras)
// //   String mnemonic;
// //   if (!indices_to_mnemonic(idx, mnemonic)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha ao montar mnemônico (verifique wordlist).");
// // #endif
// //     return false;
// //   }
// //   memset(idx, 0, sizeof(idx));

// //   // 4) (Opcional) Deriva seed BIP-39 (64B) — útil para BIP32/44 depois
// //   uint8_t seed[64];
// //   if (!mnemonic_to_seed(mnemonic, /*passphrase*/"", seed)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha ao derivar seed.");
// // #endif
// //     mnemonic.remove(0);
// //     return false;
// //   }

// //   // 5) Deriva chave de armazenamento e cifra mnemônico / seed com AES-GCM
// //   uint8_t key[32];
// //   if (!derive_storage_key(key)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha ao derivar chave de armazenamento.");
// // #endif
// //     mnemonic.remove(0);
// //     memset(seed, 0, sizeof(seed));
// //     return false;
// //   }

// //   Preferences pref;
// //   if (!pref.begin(NVS_NS, /*readOnly=*/false)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha ao abrir NVS.");
// // #endif
// //     memset(key, 0, sizeof(key));
// //     mnemonic.remove(0);
// //     memset(seed, 0, sizeof(seed));
// //     return false;
// //   }

// //   // ---- Cifrar mnemônico ----
// //   const uint8_t* pt_mn = (const uint8_t*)mnemonic.c_str();
// //   size_t pt_mn_len = mnemonic.length();
// //   std::unique_ptr<uint8_t[]> ct_mn(new uint8_t[pt_mn_len]);
// //   uint8_t iv_mn[12], tag_mn[16];
// //   gen_iv(iv_mn);
// //   if (!aes_gcm_encrypt(key, pt_mn, pt_mn_len, nullptr, 0, iv_mn, ct_mn.get(), tag_mn)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha na criptografia (mnemonic).");
// // #endif
// //     pref.end();
// //     memset(key, 0, sizeof(key));
// //     mnemonic.remove(0);
// //     memset(seed, 0, sizeof(seed));
// //     return false;
// //   }

// //   // ---- Cifrar seed ----
// //   std::unique_ptr<uint8_t[]> ct_sd(new uint8_t[64]);
// //   uint8_t iv_sd[12], tag_sd[16];
// //   gen_iv(iv_sd);
// //   if (!aes_gcm_encrypt(key, seed, 64, nullptr, 0, iv_sd, ct_sd.get(), tag_sd)) {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Falha na criptografia (seed).");
// // #endif
// //     pref.end();
// //     memset(key, 0, sizeof(key));
// //     mnemonic.remove(0);
// //     memset(seed, 0, sizeof(seed));
// //     return false;
// //   }

// //   // 6) Armazenar em NVS
// //   bool ok = true;
// //   ok &= nvs_put_blob(pref, NVS_MN,  ct_mn.get(), pt_mn_len);
// //   ok &= nvs_put_blob(pref, NVS_IV,  iv_mn, sizeof(iv_mn));
// //   ok &= nvs_put_blob(pref, NVS_TAG, tag_mn, sizeof(tag_mn));

// //   ok &= nvs_put_blob(pref, NVS_SEED, ct_sd.get(), 64);
// //   ok &= nvs_put_blob(pref, NVS_IVS,  iv_sd, sizeof(iv_sd));
// //   ok &= nvs_put_blob(pref, NVS_TAGS, tag_sd, sizeof(tag_sd));

// //   pref.end();

// //   // Limpeza de segredos da RAM
// //   memset(key, 0, sizeof(key));
// //   mnemonic.remove(0);
// //   memset(seed, 0, sizeof(seed));

// //   return ok;
// // }

// // // Exemplo de recuperação (NÃO imprime os segredos!)
// // static bool load_and_decrypt_wallet(String &mnemonic_out) {
// //   uint8_t key[32];
// //   if (!derive_storage_key(key)) return false;

// //   Preferences pref;
// //   if (!pref.begin(NVS_NS, /*readOnly=*/true)) return false;

// //   // --- Rec. mnemônico ---
// //   size_t ct_mn_len = 0;
// //   std::unique_ptr<uint8_t[]> ct_mn;
// //   if (!nvs_get_blob(pref, NVS_MN, ct_mn, ct_mn_len)) { pref.end(); return false; }

// //   uint8_t iv_mn[12], tag_mn[16];
// //   size_t dummy;
// //   std::unique_ptr<uint8_t[]> ivtmp;
// //   std::unique_ptr<uint8_t[]> tagtmp;
// //   if (!nvs_get_blob(pref, NVS_IV, ivtmp, dummy) || dummy != 12) { pref.end(); return false; }
// //   memcpy(iv_mn, ivtmp.get(), 12);
// //   if (!nvs_get_blob(pref, NVS_TAG, tagtmp, dummy) || dummy != 16) { pref.end(); return false; }
// //   memcpy(tag_mn, tagtmp.get(), 16);

// //   std::unique_ptr<uint8_t[]> pt_mn(new uint8_t[ct_mn_len + 1]);
// //   if (!aes_gcm_decrypt(key, ct_mn.get(), ct_mn_len, nullptr, 0, iv_mn, tag_mn, pt_mn.get())) {
// //     pref.end(); memset(key, 0, sizeof(key)); return false;
// //   }
// //   pt_mn[ct_mn_len] = '\0';
// //   mnemonic_out = String((const char*)pt_mn.get());

// //   pref.end();
// //   memset(key, 0, sizeof(key));
// //   return true;
// // }

// // void setup() {
// // #if !SAFE_NO_SERIAL_LEAK
// //   Serial.begin(115200);
// //   delay(1000);
// //   Serial.println("\nInicializando...");
// // #endif

// //   // Cria e armazena a carteira se não existir ainda (checando se já temos o ciphertext do mnemônico)
// //   Preferences pref;
// //   bool hasWallet = false;
// //   if (pref.begin(NVS_NS, true)) {
// //     hasWallet = pref.getBytesLength(NVS_MN) > 0;
// //     pref.end();
// //   }

// //   if (!hasWallet) {
// //     bool ok = create_and_store_wallet();
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println(ok ? "Carteira criada e armazenada com sucesso." : "Falha ao criar carteira.");
// // #endif
// //   } else {
// // #if !SAFE_NO_SERIAL_LEAK
// //     Serial.println("Carteira já existe na NVS (criptografada).");
// // #endif
// //   }

// //   // (Demonstração) Recuperar mnemônico DECIFRADO (não imprimir!)
// // #if !SAFE_NO_SERIAL_LEAK
// //   String recovered;
// //   if (load_and_decrypt_wallet(recovered)) {
// //     Serial.print("Mnemônico foi recuperado (tamanho bytes): ");
// //     Serial.println(recovered.length());
// //     // NÃO imprimir o conteúdo! (apenas para checagem manual: descomente por sua conta e risco)
// //     // Serial.println(recovered);
// //   } else {
// //     Serial.println("Falha ao recuperar mnemônico.");
// //   }
// // #endif
// // }

// // void loop() {
// //   // seu app...
// // }

// #include <Arduino.h>
// #include <Preferences.h>
// #include "bip39_wordlist.h"   // precisa do arquivo .h com as 2048 palavras

// Preferences prefs;

// #define ENTROPY_BYTES 32  // 256 bits -> 24 palavras

// uint8_t entropy[ENTROPY_BYTES];
// char mnemonic[24][12]; // cada palavra cabe aqui

// // ---------- Funções auxiliares ----------
// uint8_t getChecksumBits(uint8_t *data, size_t len) {
//   // SHA-256 para pegar o checksum
//   // (versão simplificada usando ESP32 SHA)
//   #include "mbedtls/sha256.h"
//   uint8_t hash[32];
//   mbedtls_sha256(data, len, hash, 0);
//   return hash[0] >> 4; // 8 bits -> precisamos de 256/32 = 8 bits de checksum
// }

// void generateEntropy() {
//   for (int i = 0; i < ENTROPY_BYTES; i++) {
//     entropy[i] = (uint8_t)esp_random();  // usa TRNG do ESP32-C6
//   }
// }

// void entropyToMnemonic() {
//   // Entropia + checksum -> índice das palavras
//   uint8_t checksum = getChecksumBits(entropy, ENTROPY_BYTES);

//   // total bits = 256 + 8 = 264 bits
//   uint8_t data[ENTROPY_BYTES + 1];
//   memcpy(data, entropy, ENTROPY_BYTES);
//   data[ENTROPY_BYTES] = checksum;

//   int totalBits = ENTROPY_BYTES * 8 + 8; // 264
//   int wordCount = 24; // 24 palavras
//   int bitIndex = 0;

//   for (int i = 0; i < wordCount; i++) {
//     int idx = 0;
//     for (int j = 0; j < 11; j++) {  // cada palavra usa 11 bits
//       int byteIndex = (bitIndex + j) / 8;
//       int bitInByte = 7 - ((bitIndex + j) % 8);
//       idx <<= 1;
//       idx |= (data[byteIndex] >> bitInByte) & 0x01;
//     }
//     bitIndex += 11;
//     strncpy(mnemonic[i], bip39_wordlist[idx], sizeof(mnemonic[i]));
//   }
// }

// void saveMnemonic() {
//   prefs.begin("wallet", false);  // namespace "wallet"
//   for (int i = 0; i < 24; i++) {
//     prefs.putString(String("w") + i, mnemonic[i]);
//   }
//   prefs.end();
// }

// void loadMnemonic() {
//   prefs.begin("wallet", true);
//   Serial.println("Wallet carregada da NVS:");
//   for (int i = 0; i < 24; i++) {
//     String word = prefs.getString(String("w") + i, "");
//     Serial.print(word);
//     if (i < 23) Serial.print(" ");
//   }
//   Serial.println();
//   prefs.end();
// }

// // ---------- Programa principal ----------
// void setup() {
//   Serial.begin(115200);
//   delay(1000);

//   Serial.println("=== Bitcoin Wallet Generator ESP32-C6 ===");

//   generateEntropy();
//   entropyToMnemonic();

//   Serial.println("Mnemonic gerada:");
//   for (int i = 0; i < 24; i++) {
//     Serial.print(mnemonic[i]);
//     if (i < 23) Serial.print(" ");
//   }
//   Serial.println();

//   saveMnemonic();
//   Serial.println("Mnemonic salva na NVS com sucesso!");

//   // Testar leitura
//   loadMnemonic();
// }

// void loop() {
//   // nada
// }
#include <pgmspace.h>
#include <Arduino.h>
#include <esp_random.h>
#include "mbedtls/md.h"
#include "mbedtls/pkcs5.h"

#include <Preferences.h>
#include "nvs_flash.h"
#include "nvs.h"


// BIP39 wordlist armazenada na memória flash
const char* const bip39_wordlist[2048] PROGMEM = {
  "abandon", "ability", "able", "about", "above", "absent", "absorb", "abstract",
  "absurd", "abuse", "access", "accident", "account", "accuse", "achieve", "acid",
  "acoustic", "acquire", "across", "act", "action", "actor", "actress", "actual",
  "adapt", "add", "addict", "address", "adjust", "admit", "adult", "advance",
  "advice", "aerobic", "affair", "afford", "afraid", "again", "age", "agent",
  "agree", "ahead", "aim", "air", "airport", "aisle", "alarm", "album",
  "alcohol", "alert", "alien", "all", "alley", "allow", "almost", "alone",
  "alpha", "already", "also", "alter", "always", "amateur", "amazing", "among",
  "amount", "amused", "analyst", "anchor", "ancient", "anger", "angle", "angry",
  "animal", "ankle", "announce", "annual", "another", "answer", "antenna", "antique",
  "anxiety", "any", "apart", "apology", "appear", "apple", "approve", "april",
  "arch", "arctic", "area", "arena", "argue", "arm", "armed", "armor",
  "army", "around", "arrange", "arrest", "arrive", "arrow", "art", "artefact",
  "artist", "artwork", "ask", "aspect", "assault", "asset", "assist", "assume",
  "asthma", "athlete", "atom", "attack", "attend", "attitude", "attract", "auction",
  "audit", "august", "aunt", "author", "auto", "autumn", "average", "avocado",
  "avoid", "awake", "aware", "away", "awesome", "awful", "awkward", "axis",
  "baby", "bachelor", "bacon", "badge", "bag", "balance", "balcony", "ball",
  "bamboo", "banana", "banner", "bar", "barely", "bargain", "barrel", "base",
  "basic", "basket", "battle", "beach", "bean", "beauty", "because", "become",
  "beef", "before", "begin", "behave", "behind", "believe", "below", "belt",
  "bench", "benefit", "best", "betray", "better", "between", "beyond", "bicycle",
  "bid", "bike", "bind", "biology", "bird", "birth", "bitter", "black",
  "blade", "blame", "blanket", "blast", "bleak", "bless", "blind", "blood",
  "blossom", "blouse", "blue", "blur", "blush", "board", "boat", "body",
  "boil", "bomb", "bone", "bonus", "book", "boost", "border", "boring",
  "borrow", "boss", "bottom", "bounce", "box", "boy", "bracket", "brain",
  "brand", "brass", "brave", "bread", "breeze", "brick", "bridge", "brief",
  "bright", "bring", "brisk", "broccoli", "broken", "bronze", "broom", "brother",
  "brown", "brush", "bubble", "buddy", "budget", "buffalo", "build", "bulb",
  "bulk", "bullet", "bundle", "bunker", "burden", "burger", "burst", "bus",
  "business", "busy", "butter", "buyer", "buzz", "cabbage", "cabin", "cable",
  "cactus", "cage", "cake", "call", "calm", "camera", "camp", "can",
  "canal", "cancel", "candy", "cannon", "canoe", "canvas", "canyon", "capable",
  "capital", "captain", "car", "carbon", "card", "cargo", "carpet", "carry",
  "cart", "case", "cash", "casino", "castle", "casual", "cat", "catalog",
  "catch", "category", "cattle", "caught", "cause", "caution", "cave", "ceiling",
  "celery", "cement", "census", "century", "cereal", "certain", "chair", "chalk",
  "champion", "change", "chaos", "chapter", "charge", "chase", "chat", "cheap",
  "check", "cheese", "chef", "cherry", "chest", "chicken", "chief", "child",
  "chimney", "choice", "choose", "chronic", "chuckle", "chunk", "churn", "cigar",
  "cinnamon", "circle", "citizen", "city", "civil", "claim", "clap", "clarify",
  "claw", "clay", "clean", "clerk", "clever", "click", "client", "cliff",
  "climb", "clinic", "clip", "clock", "clog", "close", "cloth", "cloud",
  "clown", "club", "clump", "cluster", "clutch", "coach", "coast", "coconut",
  "code", "coffee", "coil", "coin", "collect", "color", "column", "combine",
  "come", "comfort", "comic", "common", "company", "concert", "conduct", "confirm",
  "congress", "connect", "consider", "control", "convince", "cook", "cool", "copper",
  "copy", "coral", "core", "corn", "correct", "cost", "cotton", "couch",
  "country", "couple", "course", "cousin", "cover", "coyote", "crack", "cradle",
  "craft", "cram", "crane", "crash", "crater", "crawl", "crazy", "cream",
  "credit", "creek", "crew", "cricket", "crime", "crisp", "critic", "crop",
  "cross", "crouch", "crowd", "crucial", "cruel", "cruise", "crumble", "crunch",
  "crush", "cry", "crystal", "cube", "culture", "cup", "cupboard", "curious",
  "current", "curtain", "curve", "cushion", "custom", "cute", "cycle", "dad",
  "damage", "damp", "dance", "danger", "daring", "dash", "daughter", "dawn",
  "day", "deal", "debate", "debris", "decade", "december", "decide", "decline",
  "decorate", "decrease", "deer", "defense", "define", "defy", "degree", "delay",
  "deliver", "demand", "demise", "denial", "dentist", "deny", "depart", "depend",
  "deposit", "depth", "deputy", "derive", "describe", "desert", "design", "desk",
  "despair", "destroy", "detail", "detect", "develop", "device", "devote", "diagram",
  "dial", "diamond", "diary", "dice", "diesel", "diet", "differ", "digital",
  "dignity", "dilemma", "dinner", "dinosaur", "direct", "dirt", "disagree", "discover",
  "disease", "dish", "dismiss", "disorder", "display", "distance", "divert", "divide",
  "divorce", "dizzy", "doctor", "document", "dog", "doll", "dolphin", "domain",
  "donate", "donkey", "donor", "door", "dose", "double", "dove", "draft",
  "dragon", "drama", "drastic", "draw", "dream", "dress", "drift", "drill",
  "drink", "drip", "drive", "drop", "drum", "dry", "duck", "dumb",
  "dune", "during", "dust", "dutch", "duty", "dwarf", "dynamic", "eager",
  "eagle", "early", "earn", "earth", "easily", "east", "easy", "echo",
  "ecology", "economy", "edge", "edit", "educate", "effort", "egg", "eight",
  "either", "elbow", "elder", "electric", "elegant", "element", "elephant", "elevator",
  "elite", "else", "embark", "embody", "embrace", "emerge", "emotion", "employ",
  "empower", "empty", "enable", "enact", "end", "endless", "endorse", "enemy",
  "energy", "enforce", "engage", "engine", "enhance", "enjoy", "enlist", "enough",
  "enrich", "enroll", "ensure", "enter", "entire", "entry", "envelope", "episode",
  "equal", "equip", "era", "erase", "erode", "erosion", "error", "erupt",
  "escape", "essay", "essence", "estate", "eternal", "ethics", "evidence", "evil",
  "evoke", "evolve", "exact", "example", "excess", "exchange", "excite", "exclude",
  "excuse", "execute", "exercise", "exhaust", "exhibit", "exile", "exist", "exit",
  "exotic", "expand", "expect", "expire", "explain", "expose", "express", "extend",
  "extra", "eye", "eyebrow", "fabric", "face", "faculty", "fade", "faint",
  "faith", "fall", "false", "fame", "family", "famous", "fan", "fancy",
  "fantasy", "farm", "fashion", "fat", "fatal", "father", "fatigue", "fault",
  "favorite", "feature", "february", "federal", "fee", "feed", "feel", "female",
  "fence", "festival", "fetch", "fever", "few", "fiber", "fiction", "field",
  "figure", "file", "film", "filter", "final", "find", "fine", "finger",
  "finish", "fire", "firm", "first", "fiscal", "fish", "fit", "fitness",
  "fix", "flag", "flame", "flash", "flat", "flavor", "flee", "flight",
  "flip", "float", "flock", "floor", "flower", "fluid", "flush", "fly",
  "foam", "focus", "fog", "foil", "fold", "follow", "food", "foot",
  "force", "forest", "forget", "fork", "fortune", "forum", "forward", "fossil",
  "foster", "found", "fox", "fragile", "frame", "frequent", "fresh", "friend",
  "fringe", "frog", "front", "frost", "frown", "frozen", "fruit", "fuel",
  "fun", "funny", "furnace", "fury", "future", "gadget", "gain", "galaxy",
  "gallery", "game", "gap", "garage", "garbage", "garden", "garlic", "garment",
  "gas", "gasp", "gate", "gather", "gauge", "gaze", "general", "genius",
  "genre", "gentle", "genuine", "gesture", "ghost", "giant", "gift", "giggle",
  "ginger", "giraffe", "girl", "give", "glad", "glance", "glare", "glass",
  "glide", "glimpse", "globe", "gloom", "glory", "glove", "glow", "glue",
  "goat", "goddess", "gold", "good", "goose", "gorilla", "gospel", "gossip",
  "govern", "gown", "grab", "grace", "grain", "grant", "grape", "grass",
  "gravity", "great", "green", "grid", "grief", "grit", "grocery", "group",
  "grow", "grunt", "guard", "guess", "guide", "guilt", "guitar", "gun",
  "gym", "habit", "hair", "half", "hammer", "hamster", "hand", "happy",
  "harbor", "hard", "harsh", "harvest", "hat", "have", "hawk", "hazard",
  "head", "health", "heart", "heavy", "hedgehog", "height", "hello", "helmet",
  "help", "hen", "hero", "hidden", "high", "hill", "hint", "hip",
  "hire", "history", "hobby", "hockey", "hold", "hole", "holiday", "hollow",
  "home", "honey", "hood", "hope", "horn", "horror", "horse", "hospital",
  "host", "hotel", "hour", "hover", "hub", "huge", "human", "humble",
  "humor", "hundred", "hungry", "hunt", "hurdle", "hurry", "hurt", "husband",
  "hybrid", "ice", "icon", "idea", "identify", "idle", "ignore", "ill",
  "illegal", "illness", "image", "imitate", "immense", "immune", "impact", "impose",
  "improve", "impulse", "inch", "include", "income", "increase", "index", "indicate",
  "indoor", "industry", "infant", "inflict", "inform", "inhale", "inherit", "initial",
  "inject", "injury", "inmate", "inner", "innocent", "input", "inquiry", "insane",
  "insect", "inside", "inspire", "install", "intact", "interest", "into", "invest",
  "invite", "involve", "iron", "island", "isolate", "issue", "item", "ivory",
  "jacket", "jaguar", "jar", "jazz", "jealous", "jeans", "jelly", "jewel",
  "job", "join", "joke", "journey", "joy", "judge", "juice", "jump",
  "jungle", "junior", "junk", "just", "kangaroo", "keen", "keep", "ketchup",
  "key", "kick", "kid", "kidney", "kind", "kingdom", "kiss", "kit",
  "kitchen", "kite", "kitten", "kiwi", "knee", "knife", "knock", "know",
  "lab", "label", "labor", "ladder", "lady", "lake", "lamp", "language",
  "laptop", "large", "later", "latin", "laugh", "laundry", "lava", "law",
  "lawn", "lawsuit", "layer", "lazy", "leader", "leaf", "learn", "leave",
  "lecture", "left", "leg", "legal", "legend", "leisure", "lemon", "lend",
  "length", "lens", "leopard", "lesson", "letter", "level", "liar", "liberty",
  "library", "license", "life", "lift", "light", "like", "limb", "limit",
  "link", "lion", "liquid", "list", "little", "live", "lizard", "load",
  "loan", "lobster", "local", "lock", "logic", "lonely", "long", "loop",
  "lottery", "loud", "lounge", "love", "loyal", "lucky", "luggage", "lumber",
  "lunar", "lunch", "luxury", "lyrics", "machine", "mad", "magic", "magnet",
  "maid", "mail", "main", "major", "make", "mammal", "man", "manage",
  "mandate", "mango", "mansion", "manual", "maple", "marble", "march", "margin",
  "marine", "market", "marriage", "mask", "mass", "master", "match", "material",
  "math", "matrix", "matter", "maximum", "maze", "meadow", "mean", "measure",
  "meat", "mechanic", "medal", "media", "melody", "melt", "member", "memory",
  "mention", "menu", "mercy", "merge", "merit", "merry", "mesh", "message",
  "metal", "method", "middle", "midnight", "milk", "million", "mimic", "mind",
  "minimum", "minor", "minute", "miracle", "mirror", "misery", "miss", "mistake",
  "mix", "mixed", "mixture", "mobile", "model", "modify", "mom", "moment",
  "monitor", "monkey", "monster", "month", "moon", "moral", "more", "morning",
  "mosquito", "mother", "motion", "motor", "mountain", "mouse", "move", "movie",
  "much", "muffin", "mule", "multiply", "muscle", "museum", "mushroom", "music",
  "must", "mutual", "myself", "mystery", "myth", "naive", "name", "napkin",
  "narrow", "nasty", "nation", "nature", "near", "neck", "need", "negative",
  "neglect", "neither", "nephew", "nerve", "nest", "net", "network", "neutral",
  "never", "news", "next", "nice", "night", "noble", "noise", "nominee",
  "noodle", "normal", "north", "nose", "notable", "note", "nothing", "notice",
  "novel", "now", "nuclear", "number", "nurse", "nut", "oak", "obey",
  "object", "oblige", "obscure", "observe", "obtain", "obvious", "occur", "ocean",
  "october", "odor", "off", "offer", "office", "often", "oil", "okay",
  "old", "olive", "olympic", "omit", "once", "one", "onion", "online",
  "only", "open", "opera", "opinion", "oppose", "option", "orange", "orbit",
  "orchard", "order", "ordinary", "organ", "orient", "original", "orphan", "ostrich",
  "other", "outdoor", "outer", "output", "outside", "oval", "oven", "over",
  "own", "owner", "oxygen", "oyster", "ozone", "pact", "paddle", "page",
  "pair", "palace", "palm", "panda", "panel", "panic", "panther", "paper",
  "parade", "parent", "park", "parrot", "party", "pass", "patch", "path",
  "patient", "patrol", "pattern", "pause", "pave", "payment", "peace", "peanut",
  "pear", "peasant", "pelican", "pen", "penalty", "pencil", "people", "pepper",
  "perfect", "permit", "person", "pet", "phone", "photo", "phrase", "physical",
  "piano", "picnic", "picture", "piece", "pig", "pigeon", "pill", "pilot",
  "pink", "pioneer", "pipe", "pistol", "pitch", "pizza", "place", "planet",
  "plastic", "plate", "play", "please", "pledge", "pluck", "plug", "plunge",
  "poem", "poet", "point", "polar", "pole", "police", "pond", "pony",
  "pool", "popular", "portion", "position", "possible", "post", "potato", "pottery",
  "poverty", "powder", "power", "practice", "praise", "predict", "prefer", "prepare",
  "present", "pretty", "prevent", "price", "pride", "primary", "print", "priority",
  "prison", "private", "prize", "problem", "process", "produce", "profit", "program",
  "project", "promote", "proof", "property", "prosper", "protect", "proud", "provide",
  "public", "pudding", "pull", "pulp", "pulse", "pumpkin", "punch", "pupil",
  "puppy", "purchase", "purity", "purpose", "purse", "push", "put", "puzzle",
  "pyramid", "quality", "quantum", "quarter", "question", "quick", "quit", "quiz",
  "quote", "rabbit", "raccoon", "race", "rack", "radar", "radio", "rail",
  "rain", "raise", "rally", "ramp", "ranch", "random", "range", "rapid",
  "rare", "rate", "rather", "raven", "raw", "razor", "ready", "real",
  "reason", "rebel", "rebuild", "recall", "receive", "recipe", "record", "recycle",
  "reduce", "reflect", "reform", "refuse", "region", "regret", "regular", "reject",
  "relax", "release", "relief", "rely", "remain", "remember", "remind", "remove",
  "render", "renew", "rent", "reopen", "repair", "repeat", "replace", "report",
  "require", "rescue", "resemble", "resist", "resource", "response", "result", "retire",
  "retreat", "return", "reunion", "reveal", "review", "reward", "rhythm", "rib",
  "ribbon", "rice", "rich", "ride", "ridge", "rifle", "right", "rigid",
  "ring", "riot", "ripple", "risk", "ritual", "rival", "river", "road",
  "roast", "robot", "robust", "rocket", "romance", "roof", "rookie", "room",
  "rose", "rotate", "rough", "round", "route", "royal", "rubber", "rude",
  "rug", "rule", "run", "runway", "rural", "sad", "saddle", "sadness",
  "safe", "sail", "salad", "salmon", "salon", "salt", "salute", "same",
  "sample", "sand", "satisfy", "satoshi", "sauce", "sausage", "save", "say",
  "scale", "scan", "scare", "scatter", "scene", "scheme", "school", "science",
  "scissors", "scorpion", "scout", "scrap", "screen", "script", "scrub", "sea",
  "search", "season", "seat", "second", "secret", "section", "security", "seed",
  "seek", "segment", "select", "sell", "seminar", "senior", "sense", "sentence",
  "series", "service", "session", "settle", "setup", "seven", "shadow", "shaft",
  "shallow", "share", "shed", "shell", "sheriff", "shield", "shift", "shine",
  "ship", "shiver", "shock", "shoe", "shoot", "shop", "short", "shoulder",
  "shove", "shrimp", "shrug", "shuffle", "shy", "sibling", "sick", "side",
  "siege", "sight", "sign", "silent", "silk", "silly", "silver", "similar",
  "simple", "since", "sing", "siren", "sister", "situate", "six", "size",
  "skate", "sketch", "ski", "skill", "skin", "skirt", "skull", "slab",
  "slam", "sleep", "slender", "slice", "slide", "slight", "slim", "slogan",
  "slot", "slow", "slush", "small", "smart", "smile", "smoke", "smooth",
  "snack", "snake", "snap", "sniff", "snow", "soap", "soccer", "social",
  "sock", "soda", "soft", "solar", "soldier", "solid", "solution", "solve",
  "someone", "song", "soon", "sorry", "sort", "soul", "sound", "soup",
  "source", "south", "space", "spare", "spatial", "spawn", "speak", "special",
  "speed", "spell", "spend", "sphere", "spice", "spider", "spike", "spin",
  "spirit", "split", "spoil", "sponsor", "spoon", "sport", "spot", "spray",
  "spread", "spring", "spy", "square", "squeeze", "squirrel", "stable", "stadium",
  "staff", "stage", "stairs", "stamp", "stand", "start", "state", "stay",
  "steak", "steel", "stem", "step", "stereo", "stick", "still", "sting",
  "stock", "stomach", "stone", "stool", "story", "stove", "strategy", "street",
  "strike", "strong", "struggle", "student", "stuff", "stumble", "style", "subject",
  "submit", "subway", "success", "such", "sudden", "suffer", "sugar", "suggest",
  "suit", "summer", "sun", "sunny", "sunset", "super", "supply", "supreme",
  "sure", "surface", "surge", "surprise", "surround", "survey", "suspect", "sustain",
  "swallow", "swamp", "swap", "swarm", "swear", "sweet", "swift", "swim",
  "swing", "switch", "sword", "symbol", "symptom", "syrup", "system", "table",
  "tackle", "tag", "tail", "talent", "talk", "tank", "tape", "target",
  "task", "taste", "tattoo", "taxi", "teach", "team", "tell", "ten",
  "tenant", "tennis", "tent", "term", "test", "text", "thank", "that",
  "theme", "then", "theory", "there", "they", "thing", "this", "thought",
  "three", "thrive", "throw", "thumb", "thunder", "ticket", "tide", "tiger",
  "tilt", "timber", "time", "tiny", "tip", "tired", "tissue", "title",
  "toast", "tobacco", "today", "toddler", "toe", "together", "toilet", "token",
  "tomato", "tomorrow", "tone", "tongue", "tonight", "tool", "tooth", "top",
  "topic", "topple", "torch", "tornado", "tortoise", "toss", "total", "tourist",
  "toward", "tower", "town", "toy", "track", "trade", "traffic", "tragic",
  "train", "transfer", "trap", "trash", "travel", "tray", "treat", "tree",
  "trend", "trial", "tribe", "trick", "trigger", "trim", "trip", "trophy",
  "trouble", "truck", "true", "truly", "trumpet", "trust", "truth", "try",
  "tube", "tuition", "tumble", "tuna", "tunnel", "turkey", "turn", "turtle",
  "twelve", "twenty", "twice", "twin", "twist", "two", "type", "typical",
  "ugly", "umbrella", "unable", "unaware", "uncle", "uncover", "under", "undo",
  "unfair", "unfold", "unhappy", "uniform", "unique", "unit", "universe", "unknown",
  "unlock", "until", "unusual", "unveil", "update", "upgrade", "uphold", "upon",
  "upper", "upset", "urban", "urge", "usage", "use", "used", "useful",
  "useless", "usual", "utility", "vacant", "vacuum", "vague", "valid", "valley",
  "valve", "van", "vanish", "vapor", "various", "vast", "vault", "vehicle",
  "velvet", "vendor", "venture", "venue", "verb", "verify", "version", "very",
  "vessel", "veteran", "viable", "vibrant", "vicious", "victory", "video", "view",
  "village", "vintage", "violin", "virtual", "virus", "visa", "visit", "visual",
  "vital", "vivid", "vocal", "voice", "void", "volcano", "volume", "vote",
  "voyage", "wage", "wagon", "wait", "walk", "wall", "walnut", "want",
  "warfare", "warm", "warrior", "wash", "wasp", "waste", "water", "wave",
  "way", "wealth", "weapon", "wear", "weasel", "weather", "web", "wedding",
  "weekend", "weird", "welcome", "west", "wet", "whale", "what", "wheat",
  "wheel", "when", "where", "whip", "whisper", "wide", "width", "wife",
  "wild", "will", "win", "window", "wine", "wing", "wink", "winner",
  "winter", "wire", "wisdom", "wise", "wish", "witness", "wolf", "woman",
  "wonder", "wood", "wool", "word", "work", "world", "worry", "worth",
  "wrap", "wreck", "wrestle", "wrist", "write", "wrong", "yard", "year",
  "yellow", "you", "young", "youth", "zebra", "zero", "zone", "zoo"
};


Preferences prefs;

void initSecureNVS() {
  // Inicializa NVS
  esp_err_t err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    nvs_flash_erase();
    nvs_flash_init();
  }

  nvs_sec_cfg_t cfg; 
  // Ativa criptografia NVS
  err = nvs_flash_secure_init(&cfg);
  if (err != ESP_OK && err != ESP_ERR_NVS_NO_FREE_PAGES) {
    Serial.printf("Erro ao iniciar NVS segura: %s\n", esp_err_to_name(err));
  } else {
    Serial.println("NVS segura inicializada!");
  }
}

void saveWallet(String mnemonic) {
  prefs.begin("wallet", false);
  prefs.putString("w", mnemonic);
  prefs.end();
  Serial.println("Carteira salva na memória segura.");
}

bool loadWallet(String mnemonic) {
  prefs.begin("wallet", true);
  if (!prefs.isKey("w")) {
    prefs.end();
    return false;
  }
 
  mnemonic = prefs.getString("w", "");

  prefs.end();
  return true;
}

bool hasWallet() {
  prefs.begin("wallet", true);
  if (!prefs.isKey("w")) {
    prefs.end();
    return false;
  }

  prefs.end();
  return true;
}

void setLabelText(String text) {
  lv_label_set_text(ui_Label8, text.c_str());
  
  lv_timer_handler();
}

// Classe para geração de carteira BIP39
class BIP39Wallet {
private:
  uint8_t entropy[16]; // 128 bits de entropia para 12 palavras
  uint16_t wordIndices[12];
  String mnemonic;
  uint8_t seed[64]; // Seed de 512 bits
  
  // Função para obter palavra do PROGMEM
  String getWord(uint16_t index) {
    if (index < 2048) {
      return String(bip39_wordlist[index]);
    }
    return "";
  }
  
  // Gera entropia criptograficamente segura
  void generateEntropy() {
    Serial.println("🎲 Gerando entropia segura...");
    
    // Usa o gerador de números aleatórios do ESP32
    for (int i = 0; i < 16; i++) {
      entropy[i] = esp_random() & 0xFF;
    }
    
    // Adiciona entropia extra do ADC
    uint32_t extraEntropy = 0;
    for (int i = 0; i < 10; i++) {
      extraEntropy ^= analogRead(A0) << (i % 16);
      delayMicroseconds(100);
    }
    
    // Mistura a entropia extra
    for (int i = 0; i < 4; i++) {
      entropy[i] ^= (extraEntropy >> (i * 8)) & 0xFF;
    }
    
    Serial.print("📊 Entropia gerada: ");
    for (int i = 0; i < 16; i++) {
      Serial.printf("%02X", entropy[i]);
    }
    Serial.println();
  }
  
  // Calcula checksum SHA256
  uint8_t calculateChecksum() {
    uint8_t hash[32];
    mbedtls_md_context_t ctx;
    const mbedtls_md_info_t *info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    
    mbedtls_md_init(&ctx);
    mbedtls_md_setup(&ctx, info, 0);
    mbedtls_md_starts(&ctx);
    mbedtls_md_update(&ctx, entropy, 16);
    mbedtls_md_finish(&ctx, hash);
    mbedtls_md_free(&ctx);
    
    return hash[0]; // Primeiro byte do hash
  }
  
  // Converte entropia + checksum em índices das palavras
  void entropyToIndices() {
    Serial.println("🔄 Convertendo entropia em índices...");
    
    uint8_t checksum = calculateChecksum();
    
    // Combina entropia (128 bits) + checksum (4 bits) = 132 bits
    uint8_t combined[17];
    memcpy(combined, entropy, 16);
    combined[16] = checksum & 0xF0; // Apenas os 4 bits mais significativos
    
    // Divide em 12 grupos de 11 bits cada
    for (int i = 0; i < 12; i++) {
      uint16_t index = 0;
      int bitOffset = i * 11;
      
      // Extrai 11 bits
      for (int bit = 0; bit < 11; bit++) {
        int byteIndex = (bitOffset + bit) / 8;
        int bitIndex = 7 - ((bitOffset + bit) % 8);
        
        if (combined[byteIndex] & (1 << bitIndex)) {
          index |= (1 << (10 - bit));
        }
      }
      
      wordIndices[i] = index;
      Serial.printf("Palavra %d: índice %d = %s\n", i + 1, index, getWord(index).c_str());
    }
  }
  
  // Gera o mnemônico a partir dos índices
  void generateMnemonic() {
    Serial.println("📝 Gerando frase mnemônica...");
    mnemonic = "";
    
    for (int i = 0; i < 12; i++) {
      if (i > 0) mnemonic += " ";
      mnemonic += getWord(wordIndices[i]);
    }
    
    Serial.println("✅ Frase mnemônica gerada!");
  }
  
  // Valida o checksum da frase mnemônica
  bool validateChecksum() {
    Serial.println("🔍 Validando checksum...");
    
    // Recalcula o checksum
    uint8_t calculatedChecksum = calculateChecksum();
    
    // Extrai o checksum da última palavra
    uint16_t lastWordIndex = wordIndices[11];
    uint8_t extractedChecksum = (lastWordIndex & 0x0F) << 4;
    
    // Compara os 4 bits mais significativos
    bool valid = (calculatedChecksum & 0xF0) == (extractedChecksum & 0xF0);
    
    if (valid) {
      Serial.println("✅ Checksum válido!");
    } else {
      Serial.println("❌ Checksum inválido!");
    }
    
    return valid;
  }
  
  // Gera a seed a partir do mnemônico
  void generateSeed(const String& passphrase = "") {
    Serial.println("🌱 Gerando seed...");
    
    String salt = "mnemonic" + passphrase;
    
    // Usa PBKDF2 com SHA512
    int ret = mbedtls_pkcs5_pbkdf2_hmac_ext(
      MBEDTLS_MD_SHA512,
      (const unsigned char*)mnemonic.c_str(), mnemonic.length(),
      (const unsigned char*)salt.c_str(), salt.length(),
      2048, // iterações
      64,   // tamanho da seed (512 bits)
      seed
    );
    
    if (ret == 0) {
      Serial.println("✅ Seed gerada com sucesso!");
      Serial.print("🌱 Seed (hex): ");
      for (int i = 0; i < 64; i++) {
        Serial.printf("%02X", seed[i]);
      }
      Serial.println();
    } else {
      Serial.println("❌ Erro ao gerar seed!");
    }
  }

public:
  // Construtor
  BIP39Wallet() {
    memset(entropy, 0, sizeof(entropy));
    memset(wordIndices, 0, sizeof(wordIndices));
    memset(seed, 0, sizeof(seed));
  }
  
  // Gera uma nova carteira
  void generateWallet(const String& passphrase = "") {
    Serial.println("\n🚀 === GERADOR DE CARTEIRA BIP39 ===");
    Serial.println("ESP32-C6 - Entropia Criptográfica");
    Serial.println("=====================================\n");
    
    generateEntropy();
    entropyToIndices();
    generateMnemonic();
    
    if (validateChecksum()) {
      generateSeed(passphrase);
      saveWallet(mnemonic);
      Serial.println("\n✅ Carteira gerada com sucesso!");
    } else {
      Serial.println("\n❌ Erro na geração da carteira!");
    }
  }
  
  // Restaura carteira a partir de mnemônico
  bool restoreWallet(const String& mnemonicPhrase, const String& passphrase = "") {
    Serial.println("\n🔄 Restaurando carteira...");
    
    mnemonic = mnemonicPhrase;
    
    // Parse das palavras
    int wordCount = 0;
    int startIndex = 0;
    
    for (int i = 0; i <= mnemonicPhrase.length(); i++) {
      if (i == mnemonicPhrase.length() || mnemonicPhrase[i] == ' ') {
        if (wordCount < 12) {
          String word = mnemonicPhrase.substring(startIndex, i);
          word.toLowerCase();
          
          // Encontra o índice da palavra
          bool found = false;
          for (int j = 0; j < 2048; j++) {
            if (getWord(j) == word) {
              wordIndices[wordCount] = j;
              found = true;
              break;
            }
          }
          
          if (!found) {
            Serial.println("❌ Palavra não encontrada: " + word);
            return false;
          }
          
          wordCount++;
        }
        startIndex = i + 1;
      }
    }
    
    if (wordCount != 12) {
      Serial.println("❌ Número incorreto de palavras!");
      return false;
    }
    
    // Reconstrói a entropia
    reconstructEntropy();
    
    if (validateChecksum()) {
      generateSeed(passphrase);
      Serial.println("✅ Carteira restaurada com sucesso!");
      return true;
    }
    
    Serial.println("❌ Checksum inválido!");
    return false;
  }
  
  // Reconstrói entropia a partir dos índices
  void reconstructEntropy() {
    memset(entropy, 0, 16);
    
    for (int i = 0; i < 11; i++) { // Apenas as primeiras 11 palavras para entropia
      uint16_t index = wordIndices[i];
      int bitOffset = i * 11;
      
      for (int bit = 0; bit < 11; bit++) {
        if (index & (1 << (10 - bit))) {
          int byteIndex = (bitOffset + bit) / 8;
          int bitIndex = 7 - ((bitOffset + bit) % 8);
          entropy[byteIndex] |= (1 << bitIndex);
        }
      }
    }
  }
  
  // Getters
  String getMnemonic() { return mnemonic; }
  
  String getEntropyHex() {
    String hex = "";
    for (int i = 0; i < 16; i++) {
      if (entropy[i] < 16) hex += "0";
      hex += String(entropy[i], HEX);
    }
    hex.toUpperCase();
    return hex;
  }
  
  String getSeedHex() {
    String hex = "";
    for (int i = 0; i < 64; i++) {
      if (seed[i] < 16) hex += "0";
      hex += String(seed[i], HEX);
    }
    hex.toUpperCase();
    return hex;
  }
  
  // Exibe informações da carteira
  void displayWallet() {
    Serial.println("\n📋 === INFORMAÇÕES DA CARTEIRA ===");
    Serial.println("Entropia: " + getEntropyHex());
    Serial.println("\nFrase Mnemônica (12 palavras):");
    Serial.println("\"" + mnemonic + "\"");
    Serial.println("\nSeed (512 bits):");
    Serial.println(getSeedHex());
    Serial.println("\n⚠️  IMPORTANTE:");
    Serial.println("- Guarde sua frase mnemônica em local seguro");
    Serial.println("- NUNCA compartilhe sua frase mnemônica");
    Serial.println("- Esta frase permite acesso total aos seus fundos");
    Serial.println("================================\n");
    // char buf[32];
    // sprintf(buf, getEntropyHex());
    setLabelText(mnemonic);
  }

  void displaySavedWallet() {
    loadWallet(mnemonic);
    setLabelText(mnemonic);
  }
};

// Instância global da carteira
BIP39Wallet wallet;

char* options_str = "Criar Carteira\nVoltar";
int screen = 0; // 0 - PIN CODE 1 - MENU 2 - WALLET
bool shouldChangeScreen = false;

void showPinCodeScreen() {
  lv_disp_load_scr(ui_Screen1);
  lv_timer_handler();
  screen = 0;
}

void showMenuScreen() {

  if (hasWallet()) {
    options_str = "Ver Carteira\nVoltar";
  }

  lv_roller_set_options(ui_Roller1, options_str, LV_ROLLER_MODE_NORMAL);

  lv_disp_load_scr(ui_Screen2);
  lv_timer_handler();
  screen = 1;
}

void showNewWalletScreen() {

  lv_disp_load_scr(ui_Screen2);
  lv_timer_handler();
  screen = 2;
}

void showSavedWalletScreen() {

  lv_disp_load_scr(ui_Screen2);
  lv_timer_handler();
  
  screen = 3;
}

bool hasPinCode() {
  prefs.begin("pinCode", true);
  if (!prefs.isKey("pinCode")) {
    prefs.end();
    return false;
  }

  prefs.end();
  return true;
}

bool matchPinCode() {
  
}

void initScreen() {
  LCD_Init();
  Lvgl_Init(); 

  // delay(10);
  
  ui_init();
}

void setup() {
  Serial.begin(115200);
  
  initScreen();
  initSecureNVS();

  wallet = BIP39Wallet();

  
  // Serial.println("🔐 Gerador de Carteira BIP39 - ESP32-C6");
  // Serial.println("Comandos disponíveis:");
  // Serial.println("- 'generate' ou 'g': Gera nova carteira");
  // Serial.println("- 'restore' ou 'r': Restaura carteira existente");
  // Serial.println("- 'display' ou 'd': Mostra carteira atual");
  // Serial.println("- 'help' ou 'h': Mostra esta ajuda\n");
}


// // // void loop()
// // // {
// // //   Timer_Loop();
// // //   delay(5);
  
// // //   // delay(5);
// // //   if (screen == 0) {
// // //     lv_disp_load_scr(ui_Screen2);
// // //     screen++;
// // //   }

// // //   delay(1000);
// // //   currentOption++;

// // //   if (currentOption > 2) currentOption = 0;
  
// // //   if (currentOption != lastOption) {
// // //     lastOption = currentOption;

// // //     // Atualiza roller na interface

// // //     lv_roller_set_selected(ui_Roller1, currentOption, LV_ANIM_OFF);
// // //   }

// // //   int idx = lv_roller_get_selected(ui_Roller1);
// // //   Serial.println(idx);
// // // }

void loop() {
  
  Timer_Loop();


  // if (Serial.available()) {
  //   String command = Serial.readStringUntil('\n');
  //   command.trim();
  //   command.toLowerCase();
    
  //   if (command == "generate" || command == "g") {
  //     // Gera nova carteira
  //     wallet.generateWallet();
  //     wallet.displayWallet();
      
  //   } else if (command == "restore" || command == "r") {
  //     // Restaura carteira existente
  //     Serial.println("Digite a frase mnemônica (12 palavras):");
      
  //     // Aguarda input
  //     while (!Serial.available()) {
  //       delay(100);
  //     }
      
  //     String mnemonicInput = Serial.readStringUntil('\n');
  //     mnemonicInput.trim();
      
  //     if (wallet.restoreWallet(mnemonicInput)) {
  //       wallet.displayWallet();
  //     }
      
  //   } else if (command == "display" || command == "d") {
  //     // Exibe carteira atual
  //     if (wallet.getMnemonic().length() > 0) {
  //       wallet.displayWallet();
  //     } else {
  //       Serial.println("❌ Nenhuma carteira carregada!");
  //     }
      
  //   } else if (command == "help" || command == "h") {
  //     // Mostra ajuda
  //     Serial.println("\n🔐 Comandos disponíveis:");
  //     Serial.println("- 'generate' ou 'g': Gera nova carteira");
  //     Serial.println("- 'restore' ou 'r': Restaura carteira existente");
  //     Serial.println("- 'display' ou 'd': Mostra carteira atual");
  //     Serial.println("- 'help' ou 'h': Mostra esta ajuda\n");
      
  //   } else if (command.length() > 0) {
  //     Serial.println("❌ Comando não reconhecido. Digite 'help' para ver os comandos.");
  //   }
  // }

  //delay(2000);
  //wallet.generateWallet();
  //wallet.displayWallet();

  //delay(2000);
  
  if (shouldChangeScreen) {
    if (screen == 0) {
      showPinCodeScreen();
    } else if (screen == 1) {

      lv_disp_load_scr(ui_Screen2);
      lv_timer_handler();
    } else if (screen == 2) {

      lv_disp_load_scr(ui_Screen3);
      lv_timer_handler();
    } else {
      
      lv_disp_load_scr(ui_Screen3);
      lv_timer_handler();
    }
  }

  delay(2000);

  
  // lv_disp_load_scr(ui_Screen3);
  // lv_timer_handler();

  // wallet.displaySavedWallet();
  // delay(10000);
}