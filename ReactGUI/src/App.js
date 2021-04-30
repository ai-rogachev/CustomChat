import React from "react";
import { Route, Switch, BrowserRouter } from "react-router-dom";

import "./App.css";
import PublicChat from "./components/publicChat"
import Login from "./components/login.js"
import ChatEngine from "./engine/chatEngine.js"

class App extends React.Component {
  constructor(props) {
    super(props);
    // Обертка для Web sockets
    ChatEngine.Init();
  }

  render() {
    return (
      <BrowserRouter>
        <Switch>
          <Route exact path="/" component={Login} />
          <Route path="/chat" component={PublicChat} />
        </Switch>
      </BrowserRouter>
    );
  }

}

export default App;
