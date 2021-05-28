const {
    createECDH,
  } = require('crypto');


export default class ChatCrypto {
    #sessionKey; // все сообщения для сервера шифруются этим ключем
    #curUser;
    publicKeyMy; // публичный ключ пользователя.
    
    // Используется Протокол Ди́ффи-Хе́ллмана на эллиптических кривых
    constructor() {
        // Generate Alice's keys...
        // Другая пара формируетсся на сервер
        this.curUser = createECDH('secp256k1');
        this.publicKeyMy = this.curUser.generateKeys().toString('hex');
    }
    // На основе публичного ключа сервера
    // создается текущий ключ шифрования.
    calcSessionKey(publicServerKey) {
        let serverKey = new Buffer.from(publicServerKey, "hex");
        this.#sessionKey = this.curUser.computeSecret(serverKey);
        console.debug(this.#sessionKey);
    }


    encrypt(text) {

    }

    decrypt(text) {

    }
}