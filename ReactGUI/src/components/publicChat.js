import React from "react";

import { ChatView, ChatMessage } from "./chat.js";
import Button from "./button.js";
import Header from "./header.js";
import Label from "./label.js";
import TextBox from "./textbox.js";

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
    this.hanldePressEnter = this.hanldePressEnter.bind(this); 

    this.state = {
      inputMessage: "\n",
      inputRoom: "",
      allMessages: [],
      newMsg: new ChatMessage("me", "test message"),
    };
  }

  //-------------------------------------------------------
  hanldePressEnter(event) {
    if (event.keyCode === 13) {
      console.log("Press key " + event.keyCode);

      // send to server

      this.setState({
        inputMessage : ""
      });
    }
  }

  //-------------------------------------------------------
  // Отправить сообщение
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

  //-------------------------------------------------------
  // Получить сообщение и
  // отобращить его в общем чате
  handleReceiveText(event) {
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
  }

  //-------------------------------------------------------
  handleInputMessage(message) {
    this.setState({
      inputMessage: message,
      newMsg: new ChatMessage("me", message),
    });
  }

  handleInputRoom(event) {
    console.log("Input room " + event.target.value);
    this.setState({
      inputRoom: event.target.value
    });
  }

  //-------------------------------------------------------
  // Присоединиться к комнате или
  // создать новую комнату
  handleJoinToRoom() {
    console.log("handleJoinToRoom");
  }

  //-------------------------------------------------------
  // Покинуть комнату
  handleLeaveRoom() {
    console.log("handleLeaveRoom");
  }

  //-------------------------------------------------------
  // выйти из приложения
  handleLogout() {
    // как-то надо вернуться на страницу
    // входа в приложение
  }

  //-------------------------------------------------------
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
              <Label value="Enter room id:" />
              <input onChange = {(event) => this.handleInputRoom(event)} type="text" />
              <Button value="Join" onClick={() => this.handleJoinToRoom()} />
              <Button value="Leave" onClick={() => this.handleLeaveRoom()} />
              <Label value="Manual: For start to chat enter the room id." />
            </div>
          </div>
          <div className="common-chat">
            <div className="common-chat-header">
              <Label value="Common chat" />
              <Button value="Logout" onClick={() => this.handleLogout()} />
            </div>
            <ChatView allMessages={this.state.allMessages} />
            <div className="input-chat-box">
              <TextBox
                inValue={inputMessage}
                onTextChange={this.handleInputMessage}
                onKeyDown = {(event) => this.hanldePressEnter(event)}
              />
              <Button value="Send" onClick={() => this.handleSendText()} />
            </div>
          </div>
        </div>
      </div>
    );
  }
}

export default PublicChat;
