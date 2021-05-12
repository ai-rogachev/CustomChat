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
      inputRoom: "",
      allMessages: [],
      newMsg: new ChatMessage("me", "test message"),
      isLogout : false,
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
  // ошибка 
  handleOnError(error) {
    // обработка ошибки
    
    this.handleResLogout();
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
  handleOnReceive(response) {
    this.executeResponse(response);
  }

  //-------------------------------------------------------
  // обработчик ответа сервера - получено сообщение от пользователя
  handleResMessage(event) {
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
  // обработчик - ввод сообщения для отправки
  handleInputMessage(message) {
    this.setState({
      inputMessage: message,
      newMsg: new ChatMessage("me", message),
    });
  }

  //-------------------------------------------------------
  // обработчик - ввод номера комнаты в поле
  handleInputRoom(event) {
    console.log("Input room " + event.target.value);
    this.setState({
      inputRoom: event.target.value
    });
  }

  //-------------------------------------------------------
  // Присоединиться к комнате или
  // создать новую комнату
  handleJoinToRoom(cmd) {
    console.log("handleJoinToRoom");
  }

  //-------------------------------------------------------
  // Покинуть комнату
  handleLeaveRoom(cmd) {
    console.log("handleLeaveRoom");
  }

  //-------------------------------------------------------
  // выйти из приложения
  handleLogout() {
    let cmd = new CmdLogout();
    let json = GetJsonFromObj(cmd);

    console.log(json);

    ChatEngine.Send(json);
  }

  //-------------------------------------------------------
  // обработчик ответа сервера - выйти из приложения
  handleResLogout() {
    this.setState({
      isLogout : true
    });
  }

  //-------------------------------------------------------
  // обработка ответа сервера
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
    else if (cmd.type === "create_room")
    {
    }
    else if (cmd.type === "leave_room")
    {
    }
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
