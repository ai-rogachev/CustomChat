import React from "react";
import { Redirect } from "react-router-dom";

import { ChatView, ChatMessage } from "./chat.js";
import Button from "./button.js";
import Header from "./header.js";
import Label from "./label.js";
import TextBox from "./textbox.js";
import ChatEngine from "../engine/chatEngine.js";

function GetObjFromJson(jsonString) {
  return JSON.parse(jsonString);
}

function GetJsonFromObj(obj) {
  return JSON.stringify(obj);
}

class CmdLogout {
  static type;

  constructor() {
    this.type = "logout";
  }
}

class ReqJoinToRoom {
  static type;
  roomId;

  constructor(roomId) {
    this.type = "join_room";
    this.roomId = roomId;
  }
};

class ReqLeaveRoom {
  static type;

  constructor() {
    this.type = "leave_room";
  }
};

class ReqMessage {
  static type;
  msg

  constructor(msg) {
    this.type = "message";
    this.msg = msg;
  }
}

// https://developer.mozilla.org/ru/docs/Web/Guide/HTML/Editable_content
class PublicChat extends React.Component {
  constructor(props) {
    super(props);
    this.handleInputMessage = this.handleInputMessage.bind(this);
    this.hanldePressEnter = this.hanldePressEnter.bind(this); 

    ChatEngine.ClearListener();
    ChatEngine.AddListener_OnMsg((response) => this.handleOnReceive(response));
    ChatEngine.AddListener_OnError((response) => this.handleOnError(response));

    this.state = {
      inputMessage: "\n",
      labelChatHeader : "Common chat",
      inputRoom: "",
      allMessages: [],
      newMsg: new ChatMessage("me", "test message"),
      isLogout : false,
    };
  }

  //-------------------------------------------------------
  setDefaultLableChatHeader() {
    this.setState({
      labelChatHeader : "Common chat"
    });
  }

  //-------------------------------------------------------
  setLableChatHeader() {
    let newLabel = "Chat for ROOM = / " + this.state.inputRoom + " /";
    this.setState({
      labelChatHeader : newLabel
    });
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
  // Обработчик СЕТИ - ошибка 
  handleOnError(error) {
    // обработка ошибки
    //this.handleResLogout();
  }

  //-------------------------------------------------------
  // Обработчик КНОПКИ - Отправить сообщение в комнату
  handleSendText() {

    let request = new ReqMessage(this.state.newMsg);
    this.sendRequest(request);

    // Показать в общем окне
    let list = this.state.allMessages;
    list.push(this.state.newMsg);

    this.setState({
      allMessages: list,
    });
  }

  //-------------------------------------------------------
  // Обработчик СЕТИ - Получить сообщение и отобращить его в общем чате
  handleOnReceive(response) {
    this.executeResponse(response);
  }

  //-------------------------------------------------------
  // Обработчик ПОЛЯ - ввод сообщения для отправки
  handleInputMessage(message) {
    this.setState({
      inputMessage: message,
      newMsg: new ChatMessage("me", message),
    });
  }

  //-------------------------------------------------------
  // Обработчик ПОЛЯ - ввод номера комнаты в поле
  handleInputRoom(event) {
    this.setState({
      inputRoom: event.target.value
    });
  }

  //-------------------------------------------------------
  // Обработчик КНОПКИ - Присоединиться к комнате или создать новую комнату
  handleJoinToRoom(cmd) {
    let request = new ReqJoinToRoom(this.state.inputRoom);
    this.sendRequest(request);
  }

  //-------------------------------------------------------
  // Обработчик КНОПКИ - Покинуть комнату
  handleLeaveRoom(cmd) {
    let request = new ReqLeaveRoom();
    this.sendRequest(request);
  }

  //-------------------------------------------------------
  // Обработчик КНОПКИ - выйти из приложения
  handleLogout() {
    let request = new CmdLogout();
    this.sendRequest(request);
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА сервера - выйти из приложения
  handleResLogout() {
    this.setState({
      isLogout : true
    });
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА сервера - войти в комнату
  handleResJoinToRoom(cmd) {
    alert("Join to room " + this.state.inputRoom);
    this.setLableChatHeader();
  }

  //-------------------------------------------------------
  // обработчик ОТВЕТА сервера - выйти в комнату
  handleResLeaveRoom(cmd) {
    alert("Leave room " + this.state.inputRoom);
    this.setState(
      {inputRoom : ""}
    );
    this.setDefaultLableChatHeader();
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА - ответ сервера - получено сообщение от пользователя 
  handleResMessage(cmd) {
    console.log(`[message] Данные получены с сервера: ${cmd}`);

    // получить объект из json строки
    let chatMsg = GetObjFromJson(cmd);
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
  // Обработчик СЕТИ - обработка ответа сервера
  executeResponse(response)
  {
    console.log(response);

    let cmd = GetObjFromJson(response);
    if (cmd.type === "error")
    {
      alert("ОШИБКА: " + cmd.text);
    }
    else if (cmd.type === "logout")
    {
      this.handleResLogout();
    }
    else if (cmd.type === "message")
    {
      this.handleResMessage(cmd);
    }
    else if (cmd.type === "join_room" || 
              cmd.type === "create_room")
    {
      this.handleResJoinToRoom(cmd);
    }
    else if (cmd.type === "leave_room")
    {
      this.handleResLeaveRoom(cmd);
    }
  }

  //-------------------------------------------------------
  // Отправить запрос на сервер
  sendRequest(cmd) {
    let json = GetJsonFromObj(cmd);
    console.log(json);

    ChatEngine.Send(json);
  }

  //-------------------------------------------------------
  render() {
    const inputMessage = this.state.inputMessage;
    // Переход в окно чата
    if (this.state.isLogout) {
      return (
        <Redirect
          to={{
            pathname: "./",
            state: { user: this.state.user },
          }}
        />
      );
    }
    return (
      <div className="public-chat">
        <div>
          <Header value="TEST Web APP - PUBLIC CHAT" />
        </div>
        <div id="main">
          <div className="user-input-area">
            <div className="reg-name">
              <Label value="Enter room id:" />
              <input value={this.state.inputRoom} onChange = {(event) => this.handleInputRoom(event)} type="text" />
              <Button value="Join" onClick={() => this.handleJoinToRoom()} />
              <Button value="Leave" onClick={() => this.handleLeaveRoom()} />
              <Label value="Manual: For start to chat enter the room id." />
            </div>
          </div>
          <div className="common-chat">
            <div className="common-chat-header">
              <Label value={this.state.labelChatHeader} />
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
