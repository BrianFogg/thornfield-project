use tokio::net::TcpStream;
use tokio::io::AsyncReadExt;

pub async fn connect(address: &str)-> Result<(), std::io::Error> {
    let _stream = TcpStream::connect(address).await?;
    Ok(())
}

pub async fn receive_message(stream: &mut TcpStream) -> Result<String, std::io::Error>{
    let mut buffer = [0u8; 1024];
    let bytes_read = stream.read(&mut buffer).await?;
    let string = String::from_utf8_lossy(&buffer[..bytes_read]).into_owned();
    Ok(string)
}