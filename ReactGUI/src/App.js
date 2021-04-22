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

    // // Установка соединения через websocket
    // this.socket = new WebSocket("ws://localhost:8765");

    // this.socket.onopen = function(e) {
    //   alert("[open] Соединение установлено");
    // };

    // this.socket.onmessage = function(event) {
    //   alert(`[message] Данные получены с сервера: ${event.data}`);
    // };

    // this.socket.onclose = function(event) {
    //   if (event.wasClean) {
    //     alert(`[close] Соединение закрыто чисто, код=${event.code} причина=${event.reason}`);
    //   } else {
    //     // например, сервер убил процесс или сеть недоступна
    //     // обычно в этом случае event.code 1006
    //     alert('[close] Соединение прервано');
    //   }
    // };

    // this.socket.onerror = function(error) {
    //   alert(`[error] ${error.message}`);
    // };
  }

  handleSendText() {
    // сформировать json строку из объекта
    //const jsonMsg = GetJsonFromObj(this.state.newMsg);
    //console.log(jsonMsg);

    // получить объект из json строки
    //let chatMsg = GetObjFromJson(jsonMsg);
    //console.log(chatMsg);

    //alert("alert from PublicChat - " + this.state.inputMessage);

    // Попробовать отправить
    //this.socket.send(this.state.inputMessage);

    // Показать в общем окне
    let list = this.state.allMessages;
    list.push(this.state.newMsg);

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
