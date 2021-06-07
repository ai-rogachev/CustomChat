const {
    createCipheriv,
    createDecipheriv,
    createECDH,
  } = require('crypto');

const algorithm = 'aes-256-cbc';
 export default class ChatCrypto {
    #sessionKey; // все сообщения для сервера шифруются этим ключем
    #curUser;
    publicKeyMy; // публичный ключ пользователя.
    
    // Используется Протокол Ди́ффи-Хе́ллмана на эллиптических кривых
    constructor() {
        // Generate Alice's keys...
        // Другая пара формируетсся на сервер
        this.#curUser = createECDH('secp256k1');
        this.publicKeyMy = this.#curUser.generateKeys().toString('hex');
    }
    // На основе публичного ключа сервера
    // создается текущий ключ шифрования.
    calcSessionKey(publicServerKey) {
        let serverKey = new Buffer.from(publicServerKey, "hex");
        this.#sessionKey = this.#curUser.computeSecret(serverKey).toString('hex');
        console.debug(this.#sessionKey);
    }

    // AES 256 mode CBC
    encrypt(text) {
        console.log("encrypt");
        return this.encryptWithKey(text, this.#sessionKey);
    }
    // AES 256 mode CBC
    decrypt(text) {
        console.log("decrypt");
        return this.decryptWithKey(text, this.#sessionKey);
    }

    decryptWithKey(text, key) {
        let sicretKey = new Buffer.from(key, "hex"); // 32
        // The IV is usually passed along with the ciphertext.
        const iv = Buffer.alloc(16, 0); // Initialization vector.

        const decipher = createDecipheriv(algorithm, sicretKey, iv);

        // Encrypted using same algorithm, key and iv.
        let decrypted = decipher.update(text, 'hex', 'utf8');
        decrypted += decipher.final('utf8');

        return decrypted;
    }

    encryptWithKey(text, key) {
        let sicretKey = new Buffer.from(key, "hex"); // 32
        // The IV is usually passed along with the ciphertext.
        const iv = Buffer.alloc(16, 0); // Initialization vector.

        const cipher = createCipheriv(algorithm, sicretKey, iv);

        let encrypted = cipher.update(text, 'utf8', 'hex');
        encrypted += cipher.final('hex');

        return encrypted;
    }
    
    Test() {
        // Generate Alice's keys...
        const alice = createECDH('secp256k1');
        const aliceKey = alice.generateKeys();

        // Generate Bob's keys...
        const bob = createECDH('secp256k1');
        const bobKey = bob.generateKeys();

        // Exchange and generate the secret...
        const aliceSecret = alice.computeSecret(bobKey);

        let key = aliceSecret.toString('hex');
        console.log("key = " + key);

        let plainText = "test text for check crypto";
        
        let crypto = this.encryptWithKey(plainText, key);
        console.log("crypto = " + crypto);

        let decrypto =this.decryptWithKey(crypto, key);
        console.log("decrypto = " + decrypto);
    }

}