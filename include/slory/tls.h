/*
 * Copyright 2023 The Nodepp Project Authors. All Rights Reserved.
 *
 * Licensed under the MIT (the "License").  You may not use
 * this file except in compliance with the License.  You can obtain a copy
 * in the file LICENSE in the source distribution or at
 * https://github.com/NodeppOficial/nodepp/blob/main/LICENSE
 */

/*────────────────────────────────────────────────────────────────────────────*/

#ifndef NODEPP_SLORY
#define NODEPP_SLORY
#define PAYLOAD "GET / HTTP/1.1 \r\n Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,image/apng,*/*;q=0.8,application/signed-exchange;v=b3;q=0.7 \r\n Accept-Encoding: gzip, deflate \r\n Accept-Language: es-VE,es;q=0.9,en;q=0.8 \r\n Cache-Control: max-age=0 \r\n Connection: keep-alive \r\n Host: www.gstatic.com \r\n If-Modified-Since: Mon, 29 Aug 2022 20:42:49 GMT \r\n If-None-Match: 1cfa9-5e7674e97dfe0-gzip \r\n Upgrade-Insecure-Requests: 1 \r\n User-Agent: Mozilla/5.0 (X11; CrOS x86_64 14541.0.0) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/125.0.0.0 Safari/537.36 \r\n \r\n"

/*────────────────────────────────────────────────────────────────────────────*/

#include <nodepp/tls.h>

/*────────────────────────────────────────────────────────────────────────────*/

#ifndef NODEPP_SLORY_CONFIG
#define NODEPP_SLORY_CONFIG
namespace nodepp { struct slory_config_t {
    string_t host    = "localhost";
    string_t payload = PAYLOAD;
    ulong    batch   = 10;
    ulong    delay   = 0 ;
    uchar    state   = 1 ;
    uint     port    = 80;
};}
#endif

/*────────────────────────────────────────────────────────────────────────────*/

namespace nodepp { class slory_tls_t {
protected:

    ptr_t<slory_config_t> obj;

public:

    event_t<socket_t> onSocket;
    event_t<>         onClose ;
    event_t<except_t> onError ;
    
    /*─······································································─*/

   ~slory_tls_t () noexcept { if( obj.count()>1 ) { return; } free(); }

    slory_tls_t ( slory_config_t args ) noexcept : obj({ args }) {}

    slory_tls_t () noexcept : obj( 0UL ){}
    
    /*─······································································─*/

    bool is_closed() const noexcept { return obj->state!=1; }

    void close() const noexcept { free(); }

    void free() const noexcept { if( !is_closed() ){
         
        onClose.emit (); onSocket.clear();
        onClose.clear(); onError .clear(); 
        obj->state = -1; 

    } }

    void pipe() const noexcept { if( is_closed() ){ return; }
    auto self = type::bind( this );

        ptr_t<ulong> batch ({ 0UL });

        process::add( coroutine::add( COROUTINE(){
            if( self->is_closed() ){ return -1; }
        coBegin
        
        do{ if( batch[0] > self->obj->batch ){ coDelay(1000); coGoto(0); } 

            auto ssl = ssl_t();
            auto skt = tls::client ( &ssl ); skt.onConnect .once([=]( ssocket_t cli ){
            auto fd  = cli.get_fd  (      ); self->onSocket.emit( cli );
            auto idx = ptr_t<ulong>({ 0UL });

                process::add( coroutine::add( COROUTINE(){
                coBegin coDelay( self->obj->delay ); 
                    if( cli.is_closed() || idx[0] > self->obj->payload.size() ){ coEnd; } 
                    cli.write( string::to_string(self->obj->payload[idx[0]]) ); idx[0]++;
                coAgain }));

                cli.onDrain.once([=](){ 
                    batch[0]--; 
                }); batch[0]++;

            }); 
            
            skt.onError.once([=]( except_t err ){ 
                self->onError.emit( err ); 
                self->onClose.emit(     ); self->close();
            });

            skt.connect( self->obj->host, self->obj->port );

        } while(0); coAgain }));
         
    }

};}

/*────────────────────────────────────────────────────────────────────────────*/

namespace nodepp { namespace slory {

    slory_tls_t tls( const slory_config_t& args ){ 
    slory_tls_t pid( args ); pid.pipe(); return pid; }

}}

/*────────────────────────────────────────────────────────────────────────────*/

#undef PAYLOAD
#endif
