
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
        this.socket.onmessage = event => {
            console.debug("WebSocket message received:", event);
            
            ChatEngine.OnMessage(event);
        };
        this.socket.onerror = ChatEngine.onError;
        this.socket.onclose = function(event) {
            if (event.wasClean) {
                alert(`[close] Соединение закрыто чисто, код=${event.code} причина=${event.reason}`);
              } else {
                // например, сервер убил процесс или сеть недоступна
                // обычно в этом случае event.code 1006
                alert('[close] Соединение прервано');
              }
        };
    }

    static Init() {
        this.#self = new ChatEngine();
    }

    static OnMessage(event) {
        console.log("OnMessage");
        for (let index = 0; index < ChatEngine.#onMsg.length; index++) {
            const callback = ChatEngine.#onMsg[index];
            callback(event.data);
        }
    }

    static onError(error) {
        for (let index = 0; index < ChatEngine.#onError.length; index++) {
            const callback = ChatEngine.#onError[index];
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

    static ClearListener() {
        ChatEngine.#onMsg = [];
        ChatEngine.#onError = [];
    }
}
