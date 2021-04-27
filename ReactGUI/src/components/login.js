import React from "react";
import { Redirect } from "react-router-dom";

class Login extends React.Component {
  constructor(props) {
    super(props);
    this.state = {
      username: "",
      isAuthenticated: false,
      user: null,
      isSubmitting: false,
      errorMessage: "",
    };
  }

  render() {
    if (this.state.isAuthenticated) {
      return (
        <Redirect
          to={{
            pathname: "./publicChat.js",
            state: { user: this.state.user },
          }}
        />
      );
    }

    return (
      <div className="App">
        <h1>COMET CHAT</h1>
        <p>
          Create an account through your CometChat dashboard or login with one
          of our test users, superhero1, superhero2, etc.
        </p>
        <form className="form" onSubmit={this.onSubmit}>
          <input onChange={this.handleInputChange} type="text" />
          <span className="error">{this.state.errorMessage}</span>
          {this.state.isSubmitting ? (
            <img alt="Spinner component" className="App-logo" />
          ) : (
            <input
              type="submit"
              disabled={this.state.username === ""}
              value="LOGIN"
            />
          )}
        </form>
      </div>
    );
  }
}

export default Login;
