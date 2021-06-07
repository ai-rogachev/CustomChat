import ChatCrypto from "./publicChatCrypto.js"

export default class ChatEngine {
    static #onMsg = [];
    static #onError = [];
    static #onClose = [];
    static #self;
    static socket;
    static chatCrypto;
    static #isAuthenticated = false; // пользователь авторизован

    constructor() {
        // Установка соединения через websocket
        //this.socket = new WebSocket("ws://127.0.0.1:8095");
        this.socket = new WebSocket("ws://188.243.16.111:8095");

        this.socket.onopen = function(e) {
            console.log("[open] Соединение 1 установлено");
        };
        this.socket.onmessage = event => {
            console.debug("WebSocket message received:", event);
            ChatEngine.OnMessage(event);
        };
        this.socket.onerror = ChatEngine.onError;
        this.socket.onclose = ChatEngine.onClose;

        this.chatCrypto = new ChatCrypto();
    }

    static Init() {
        this.#self = new ChatEngine();
    }

    static OnMessage(event) {
        console.log("OnMessage");
        let msg = event.data;
        // расшифровка сообщения
        let decrypt = msg;
        if (ChatEngine.#isAuthenticated)
            decrypt = ChatEngine.#self.chatCrypto.decrypt(msg);

        for (let index = 0; index < ChatEngine.#onMsg.length; index++) {
            const callback = ChatEngine.#onMsg[index];
            callback(decrypt);
        }
    }

    static onError(error) {
        for (let index = 0; index < ChatEngine.#onError.length; index++) {
            const callback = ChatEngine.#onError[index];
            callback(error);
        }
    }

    static onClose(event) {
        if (event.wasClean) {
            console.log(`[close] Соединение закрыто чисто, код=${event.code} причина=${event.reason}`);
          } else {
            // например, сервер убил процесс или сеть недоступна
            // обычно в этом случае event.code 1006
            for (let index = 0; index < ChatEngine.#onClose.length; index++) {
                const callback = ChatEngine.#onClose[index];
                callback();
            }
        }
    }

    // отправить сообщение на сервер
    static Send(msg, cryptFlag) {
        console.log(msg);
        // шифрование сообщения
        let crypt = msg;
        if (ChatEngine.#isAuthenticated)
            crypt =  ChatEngine.#self.chatCrypto.encrypt(msg);
        ChatEngine.#self.socket.send(crypt);
    }

    // добавить подпищика на получение сообщений
    static AddListener_OnMsg(onMsg) {
        ChatEngine.#onMsg.push(onMsg);
    }

    // добавить подпищика на получение сообщений
    static AddListener_OnError(onError) {
        ChatEngine.#onError.push(onError);
    }

    // добавить подпищика на закрытие соединения
    static AddListener_OnClose(onClose) {
        ChatEngine.#onClose.push(onClose);
    }

    static ClearListener() {
        ChatEngine.#onMsg = [];
        ChatEngine.#onError = [];
    }

    static InitSessionKey(serverPublicKey) {
        ChatEngine.#self.chatCrypto.calcSessionKey(serverPublicKey);
    }

    static GetPublicKey() {
        return ChatEngine.#self.chatCrypto.publicKeyMy;
    }

    static TestCrypto() {
        ChatEngine.#self.chatCrypto.Test();
    }

    static ClientAuthenticated() {
        ChatEngine.#isAuthenticated = true;
    }

    static ClientLogout() {
        ChatEngine.#isAuthenticated = false;
    }
}
