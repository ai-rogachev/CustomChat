import React from "react";
import { Route, Switch, BrowserRouter } from "react-router-dom";

import "./App.css";
import PublicChat from "./components/publicChat"
import Login from "./components/login.js"

class App extends React.Component {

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
