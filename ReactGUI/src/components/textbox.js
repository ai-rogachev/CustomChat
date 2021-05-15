import React from "react";

export default class TextBox extends React.Component {
  constructor(props) {
    super(props);
    this.handleChange = this.handleChange.bind(this);
    this.handlePress = this.handlePress.bind(this);
    this.disabledInput = props.disabledInput;
  }

  handleChange(event) {
    this.props.onTextChange(event.target.value);
  }

  handlePress(event) {
    this.props.onKeyDown(event);
  }

  render() {
    const inValue = this.props.inValue;
    const disable = this.props.disabledInput;
    return (
      <textarea
        name="text"
        className="text-box"
        value={inValue}
        onChange={this.handleChange}
        onKeyDown={this.handlePress}
        disabled= {(disable) ? "disabled" : ""}
      ></textarea>
    );
  }
}
