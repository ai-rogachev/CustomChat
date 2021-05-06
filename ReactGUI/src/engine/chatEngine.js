
export default class ChatEngine {
    static #onMsg = [];
    static #onError = [];
    static #self;
    static socket;

    constructor() {
        // Установка соединения через websocket
        this.socket = new WebSocket("ws://localhost:8765");

        this.socket.onopen = function(e) {
            console.log("[open] Соединение 1 установлено");
        };
        this.socket.onmessage = this.OnMessage;
        this.socket.onerror = this.onError;
    }

    static Init() {
        this.#self = new ChatEngine();
    }

    static OnMessage(event) {
        for (let index = 0; index < this.DonMsg.length; index++) {
            const callback = this.#onMsg[index];
            callback(event);
        }
    }

    static onError(error) {
        for (let index = 0; index < this.#onError.length; index++) {
            const callback = this.#onMsg[index];
            callback(error);
        }
    }

    // отправить сообщение на сервер
    static Send(msg) {
        console.log(msg);
        console.log(ChatEngine.#self.socket);
        
        ChatEngine.#self.socket.send(msg);
    }

    // добавить подпищика на получение сообщений
    static AddListener_OnMsg(onMsg) {
        ChatEngine.#onMsg.push(onMsg);
    }

    // добавить подпищика на получение сообщений
    static AddListener_OnError(onError) {
        ChatEngine.#onError.push(onError);
    }
}
