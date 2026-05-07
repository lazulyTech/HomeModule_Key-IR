# HomeModule_template

自作IoTの子機用テンプレート

親機: [HomeController](https://github.com/lazulyTech/HomeController)

## 使い方
1. `private.hpp` の作成  
  `private_template.hpp` を `private.hpp` にリネームし、4行目のMACアドレスをHomeController(親機)のものに書き換えます。
2. 動作ON/OFF時の動作の設定  
```
void OnDataRecv(const uint8_t* macAddr, const uint8_t* data, int len){
  dataStruct buf;
  memcpy(&buf, data, sizeof(buf));

  digitalWrite(LED_B, HIGH);

  if (buf.state == false) {
    switch_off();
  }
  if (buf.state == true) {
    switch_on();
  }
  
  digitalWrite(LED_B, LOW);
}
```
の部分を書き換えます。`state`の各メンバに応じて書くのも良いでしょう。

