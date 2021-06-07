import React from 'react'
import './styles/drawer.css'

export default class Backdrop extends React.Component {
    render () {
        return (
            <div className="backdrop" onClick={this.props.close}></div>
        )
    }
}