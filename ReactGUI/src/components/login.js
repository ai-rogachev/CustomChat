import React from "react";
import { Redirect } from "react-router-dom";
import ChatEngine from "../engine/chatEngine.js";
import Button from "./button.js";

import arrow1 from "./img/arrow1.png"
import arrow2 from "./img/arrow2.png"

function GetObjFromJson(jsonString) {
  return JSON.parse(jsonString);
}

function GetJsonFromObj(obj) {
  return JSON.stringify(obj);
}
class CmdLogin {
  name;
  static type;

  constructor(log) {
    this.name = log;
    this.type = "login";
  }
}

class Login extends React.Component {
  // конструктор - кэп
  constructor(props) {
    super(props);

    ChatEngine.AddListener_OnMsg((response) => this.handleOnReceive(response));

    this.state = {
      username: "", // имя пользователя - кэп
      isAuthenticated: false, // пользователь авторизован
      isSubmitting: false, // запрос отправлен
    };

  };

  // отправить запрос на авторизацию
  handleLogin () {
    /*
      https://nodejs.org/api/crypto.html
      отправить логин и публичный ключ для
      взаимодействия с сервером
    */

    let cmd = new CmdLogin(this.state.username);
    let json = GetJsonFromObj(cmd);

    ChatEngine.Send(json);
  };

  // обработка ответа сервера
  handleOnReceive (response) {
    let cmd = GetObjFromJson(response);
    if (cmd.type === "error")
    {
      alert("ОШИБКА: " + cmd.text);
    }
    else if (cmd.type === "accept_login")
    {
      this.setState(
        {isAuthenticated: true}
      );
    }
  };

  // ввод логина
  handleInputChange(event) {
    this.setState({
      username: event.target.value
    });
  };

  render() {
    // Переход в окно чата
    if (this.state.isAuthenticated) {
      return (
        <Redirect
          to={{
            pathname: "./chat",
            state: { username: this.state.username },
          }}
        />
      );
    }
    // Отображение первой страницы
    return (
      <div className="App">
	    		<div className="col-lg-12">
					  <h3>Another one handmade application</h3>
					  <h1>Welcome To MyMessenger</h1>
	    		</div>
          <div className="col-lg-2">
	    			<h5>Like a hobby</h5>
	    			<p>Simple client and simple server as result of learning socket programming.</p>
	    			<img className="hidden-xs hidden-sm hidden-md" src={arrow1} alt="description"/>
	    		</div>       
          <div className="Login">
            <p>
              Login with one of your username. It can be anything. 
              All history doesn't save after logout and your login username too. 
              Change it every time if you wont.
            </p>
            <input onChange = {(event) => this.handleInputChange(event)} type="text" />
            <Button value="Login" onClick={() => this.handleLogin()} />
          </div>
          <div className="col-lg-2">
	    			<img className="hidden-xs hidden-sm hidden-md" src={arrow2} alt="description"/>
	    			<h5>Simple Design</h5>
	    			<p>Minimalistic style of the application with minimal features.</p>
	    		</div>
          <div className="col-lg-12">
            <h3>Just send message...</h3>
            <h3>Just for fun :))</h3>
	    		</div>
      </div>
    );
  }
}

export default Login;
