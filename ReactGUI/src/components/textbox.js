import React from "react";

export default class TextBox extends React.Component {
  constructor(props) {
    super(props);
    this.handleChange = this.handleChange.bind(this);
    this.handlePress = this.handlePress.bind(this);
  }

  handleChange(event) {
    this.props.onTextChange(event.target.value);
  }

  handlePress(event) {
    this.props.onKeyDown(event);
  }

  render() {
    const inValue = this.props.inValue;
    return (
      <textarea
        name="text"
        className="text-box"
        value={inValue}
        onChange={this.handleChange}
        onKeyDown={this.handlePress}
      ></textarea>
    );
  }
}
