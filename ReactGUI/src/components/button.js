export default function Button(props) {
  return (
    <button className="button" 
      onClick={props.onClick} 
      disabled={props.disabledInput}>
      {props.value}
      {props.children}
    </button>
  );
}
