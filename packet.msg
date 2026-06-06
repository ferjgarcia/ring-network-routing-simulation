packet Packet {
    int source;
    int destination;
    int hopCount = 0;
    //agrego esto, para el algoritmo
    bool IsHello = false;
    bool IsEcho = false;
    int HelloOrigen = -1;    // para saber quien mando el hello
    int HelloDestino = -1;   // para saber a donde enviar el hello
}
