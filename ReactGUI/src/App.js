import React from "react";

import "./App.css";
import { ChatView, ChatMessage } from "./components/chat.js";
import Button from "./components/button.js";
import Header from "./components/header.js";
import InputBox from "./components/inputbox.js";
import Label from "./components/label.js";
import TextBox from "./components/textbox.js";

function GetObjFromJson(jsonString) {
  return JSON.parse(jsonString);
}

function GetJsonFromObj(obj) {
  return JSON.stringify(obj);
}

// https://developer.mozilla.org/ru/docs/Web/Guide/HTML/Editable_content
class PublicChat extends React.Component {
  constructor(props) {
    super(props);
    this.handleInputMessage = this.handleInputMessage.bind(this);

    this.state = {
      inputMessage: "",
      allMessages: [],
      newMsg: new ChatMessage("me", "test message"),
    };

    // Установка соединения через websocket
    this.socket = new WebSocket("ws://localhost:8765");

    this.socket.onopen = function(e) {
      console.log("[open] Соединение установлено");
    };

    this.socket.onmessage = event => {
      console.log(`[message] Данные получены с сервера: ${event.data}`);

      // получить объект из json строки
      let chatMsg = GetObjFromJson(event.data);
      chatMsg.received = true;
      chatMsg.id = ++ChatMessage.lastId;

      // добавить в общий список
      let list = this.state.allMessages;
      list.push(chatMsg);
  
      this.setState({
        allMessages: list,
      });
    };

    this.socket.onclose = function(event) {
      if (event.wasClean) {
        console.log(`[close] Соединение закрыто чисто, код=${event.code} причина=${event.reason}`);
      } else {
        // например, сервер убил процесс или сеть недоступна
        // обычно в этом случае event.code 1006
        console.log('[close] Соединение прервано');
      }
    };

    this.socket.onerror = function(error) {
      console.log(`[error] ${error.message}`);
    };
  }

  handleSendText() {
    // сформировать json строку из объекта
    const jsonMsg = GetJsonFromObj(this.state.newMsg);

    console.log(jsonMsg);

    // Попробовать отправить
    this.socket.send(jsonMsg);

    // Показать в общем окне
    let list = this.state.allMessages;
    list.push(this.state.newMsg);

    this.setState({
      allMessages: list,
    });
  }

  handleReceiveText(event) {
    console.log(`[message] Данные получены с сервера: ${event.data}`);

    // получить объект из json строки
    let chatMsg = GetObjFromJson(event.data);
    chatMsg.received = true;
    chatMsg.id = ++ChatMessage.lastId;

    console.log("Измененные данные " + GetObjFromJson(chatMsg));

    // добавить в общий список
    let list = this.state.allMessages;
    list.push(chatMsg);

    this.setState({
      allMessages: list,
    });
  }

  handleInputMessage(message) {
    this.setState({
      inputMessage: message,
      newMsg: new ChatMessage("me", message),
    });
  }

  render() {
    const inputMessage = this.state.inputMessage;
    return (
      <div className="public-chat">
        <div>
          <Header value="TEST Web APP - PUBLIC CHAT" />
        </div>
        <div id="main">
          <div className="user-input-area">
            <div className="reg-name">
              <Label value="Enter your name:" />
              <InputBox />
              <Button
                value="Join to chat"
                //onClick = { () => this.handleConnect() }
              />
            </div>
            <div className="input-chat-box">
              <TextBox
                inValue={inputMessage}
                onTextChange={this.handleInputMessage}
              />
              <Button value="Send" onClick={() => this.handleSendText()} />
            </div>
          </div>
          <div className="common-chat">
            <Label value="Common chat" />
            <ChatView allMessages={this.state.allMessages} />
          </div>
        </div>
      </div>
    );
  }
}

function App() {
  return <PublicChat />;
}

export default App;
