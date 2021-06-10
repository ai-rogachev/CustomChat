import React from "react";
import { Redirect } from "react-router-dom";

import { ChatView, ChatMessage } from "./chat.js";
import Button from "./button.js";
import Header from "./header.js";
import Label from "./label.js";
import TextBox from "./textbox.js";
import ChatEngine from "../engine/chatEngine.js";
import { UsersList, ChatUser } from "./usersList.js"
import SlideDrawer from "./drawer.js"
import Backdrop from "./backdrop.js"
import menuIcon from "./img/menu.png"
import notify from './sound/splash.mp3';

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

// https://developer.mozilla.org/ru/docs/Web/Guide/HTML/Editable_content
class PublicChat extends React.Component {
  constructor(props) {
    super(props);
    this.handleInputMessage = this.handleInputMessage.bind(this);
    this.hanldePressEnter = this.hanldePressEnter.bind(this); 

    ChatEngine.ClearListener();
    ChatEngine.AddListener_OnMsg((response) => this.handleOnReceive(response));
    ChatEngine.AddListener_OnError((response) => this.handleOnError(response));
    ChatEngine.AddListener_OnClose( () => this.handleOnClose());

    this.state = {
      inputMessage: "\n",
      labelChatHeader : "Common chat",
      inputRoom: "",
      allMessages: [],
      users: [],
      newMsg: new ChatMessage("me", "test message"),
      isLogout : false,
      username : "",
      connectionClosed : false,
      disabledInput : true,
      openDrawer : true
    };
  }

  //-------------------------------------------------------
  drawerToggleClickHandler = () => {
    this.setState({
      openDrawer: !this.state.openDrawer
    })
  }  

  //-------------------------------------------------------
  backdropClickHandler = () => {
    this.setState({
      openDrawer: false
    })
  }

  //-------------------------------------------------------
  playNotification() {  
    let audio = new Audio(notify);
    audio.play();
  }
  
  //-------------------------------------------------------
  setDefaultLableChatHeader() {
    this.setState({
      labelChatHeader : "Common chat"
    });
  }

  //-------------------------------------------------------
  setLableChatHeader() {
    let newLabel = "ROOM = " + this.state.inputRoom;
    this.setState({
      labelChatHeader : newLabel
    });
  }

  //-------------------------------------------------------
  hanldePressEnter(event) {
    if (event.keyCode === 13) {
      // send to server
      this.handleSendText();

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
  // Обработчик СЕТИ - соединение закрыто сервером
  handleOnClose() {
    this.setState({
      connectionClosed : true
    });
  }

  //-------------------------------------------------------
  // Обработчик КНОПКИ - Отправить сообщение в комнату
  handleSendText() {
/*
    1. Шифровать сообщение от пользователя 
*/
    // надо потом заменить "you" на имя пользователя
    this.sendRequest(this.state.newMsg);

    // Показать в общем окне
    let list = this.state.allMessages;
    list.push(this.state.newMsg);

    this.setState({
      allMessages : list,
      inputMessage : ""
    });

    // Прокрутка до последнего элемента.
    this.scrollToBottom();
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
      newMsg: new ChatMessage(this.state.username, message),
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
    /*
    1. Сформировать новый ключ для общения с пользователями в комнате.
    2. Зашифровать запрос на сервер.
    */
  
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

    ChatEngine.ClientLogout();

    this.setState({
      isLogout : true
    });
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА сервера - войти в комнату
  handleResJoinToRoom(cmd) {
    /*
      Сервер присылает всех пользователей комнаты
      и их публичные ключи.

      Для каждого пользователся вычисляем ОБЩИЙ КЛЮЧ
    */

    // заполнить список пользователей в комнате
    let list = this.state.users;
    console.log(cmd);
    for( var i = 0; i < cmd.users.length; i++) {
      let newUser = new ChatUser(cmd.users[i]);
      list.push(newUser);
    }

    this.setLableChatHeader();
    this.setState({
      disabledInput : false,
      openDrawer : false,
      users : list,
    });
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА сервера - войти в комнату
  handleResFillUsersList(cmd) {
    // Заполнить список пользователей комнаты
    let list = this.state.users;
    for (var user in cmd.users) {
      let newUser = new ChatUser(user);
      list.push(newUser);
    }

    this.setState({
      users : list,
    });
  }

  //-------------------------------------------------------
  // обработчик ОТВЕТА сервера - выйти в комнату
  handleResLeaveRoom(cmd) {
    // очитстить списсок сообщений
    let list = this.state.allMessages;
    while (list.length > 0) {
      list.pop();
    }
    // очистить список пользователей в комнате
    let users = this.state.users;
    while (users.length > 0) {
      users.pop();
    }
    
    this.setState({
      inputRoom : "",
      disabledInput : true,
      allMessages : list,
      users : users
    });
    this.setDefaultLableChatHeader();
  }

  //-------------------------------------------------------
  // Другой пользователь покинул комнату
  handleResOtherLeaveRoom(cmd) {
    // Найти в списке того пользователя который вышел
    let list = this.state.users;
    for( var i = 0; i < list.length; i++) { 
      if ( list[i].name === cmd.user) { 
        list.splice(i, 1); 
      }
    }
    // удалить его из 
    this.setState({
      users : list,
    });
  }

  //-------------------------------------------------------
  // Другой пользователь вошел в комнату
  handleResOtherJoinRoom(cmd) {
    let list = this.state.users;
    let newUser = new ChatUser(cmd.user);
    
    if (cmd.user === this.state.username)
      return;

    list.push(newUser);
    this.setState({
      users : list,
    });
  }

  //-------------------------------------------------------
  // Обработчик ОТВЕТА - ответ сервера - получено сообщение от пользователя 
  handleResMessage(cmd) {
    // не показывать свои сообщения
    if (cmd.sender.uid === this.state.username)
      return;

    // Звуковое оповещение
    this.playNotification();

    var now = new Date();
    var nowStr = now.toLocaleTimeString();
    cmd.received = true;
    cmd.id = ++ChatMessage.lastId;
    cmd.time = nowStr;

    // добавить в общий список
    let list = this.state.allMessages;
    list.push(cmd);

    this.setState({
      allMessages: list,
    });

    // Прокрутка до последнего элемента.
    this.scrollToBottom();
  }

  scrollToBottom() {
    const chat = document.getElementById("chatList");
    chat.scrollTop = chat.scrollHeight;
  };

  //-------------------------------------------------------
  // Обработчик СЕТИ - обработка ответа сервера
  executeResponse(response)
  {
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
    else if (cmd.type === "res_join_room")
    {
      this.handleResJoinToRoom(cmd);
    }
    else if (cmd.type === "leave_room")
    {
      this.handleResLeaveRoom(cmd);
    }
    else if (cmd.type === "res_other_join_room")
    {
      // добавить в список пользователей
      this.handleResOtherJoinRoom(cmd);
    }
    else if (cmd.type === "res_other_leave_room")
    {
      // удалить из списка пользователей
      this.handleResOtherLeaveRoom(cmd);
    }

  }

  //-------------------------------------------------------
  // Отправить запрос на сервер
  sendRequest(cmd) {
    let json = GetJsonFromObj(cmd);
    console.log(json);

    ChatEngine.Send(json, true);
  }

  //-------------------------------------------------------
  render() {
    const inputMessage = this.state.inputMessage;
    // Переход в окно чата
    if (this.state.isLogout || 
      this.state.connectionClosed ||
      !this.props.location.state) {
      return (
        <Redirect
          to={{
            pathname: "./"
          }}
        />
      );
    }

    // Warning !!!
    this.state.username = this.props.location.state.username;

    return (
      <div className="public-chat">
        <div id="main">
          <SlideDrawer show={this.state.openDrawer}>
            <div className="reg-name">
              <Label value={"Hi " + this.state.username} />
              <Label value="Enter room id:" />
              <input 
                value={this.state.inputRoom} 
                onChange = {(event) => this.handleInputRoom(event)} 
                type="text" 
              />
              <Button value="Join" onClick={() => this.handleJoinToRoom()} disabledInput={!this.state.disabledInput}/>
              <Button value="Leave" onClick={() => this.handleLeaveRoom()} disabledInput={this.state.disabledInput}/>
              <Label value="Users in room"/>
              <UsersList users={this.state.users}/>
            </div>
          </SlideDrawer>
          <div className="common-chat">
            <div id="main-header">
              <Button onClick={() => this.drawerToggleClickHandler()}>
                <img id="menu-icon" src={menuIcon} />
              </Button>
              <Header value="GOLDFISH CHAT" />
            </div>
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
                disabledInput = {this.state.disabledInput}
              />
              <Button value="Send" 
                onClick={() => this.handleSendText()} 
                disabledInput = {this.state.disabledInput}
              />
            </div>
          </div>
        </div>
      </div>
    );
  }
}

export default PublicChat;