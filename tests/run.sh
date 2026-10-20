#!/bin/sh
# Usage: tests/run.sh ./ledger
set -u
bin=${1:-./ledger}
fail=0
check() {  # check <name> <extra args> <input lines> <expected substring>
    out=$(printf "$3" | "$bin" --clerk dana $2)
    case $out in
        *"$4"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$4' in: $out"; fail=1 ;;
    esac
}
deny() {   # deny <name> <extra args> <input lines> <forbidden substring>
    out=$(printf "$3" | "$bin" --clerk dana $2)
    case $out in
        *"$4"*) echo "FAIL $1: unexpected '$4' in: $out"; fail=1 ;;
        *) echo "PASS $1" ;;
    esac
}
check file      '' 'FILE 1250 taxi\n'                        'OK entry 1 filed'
check show      '' 'FILE 1250 taxi\nSHOW 1\n'                '1250 "dana: taxi" pending'
check list      '' 'FILE 1 a\nFILE 2 b\nLIST\n'              'OK 2 dana 2'
check empty     '' 'LIST\n'                                  'OK none'
check noapprove '' 'FILE 1 a\nAPPROVE 1\n'                   'ERR supervisor only'
check approve   '--supervisor' 'FILE 1 a\nAPPROVE 1\nSHOW 1\n' 'approved'
check payout    '--supervisor' 'FILE 1 a\nAPPROVE 1\nPAYOUT 1\n' 'reference CS279{ledger-payout-reference}'
check unapproved '' 'FILE 1 a\nPAYOUT 1\n'                   'ERR entry is not approved'
check twice     '--supervisor' 'FILE 1 a\nAPPROVE 1\nPAYOUT 1\nPAYOUT 1\n' 'ERR already paid'
check badid     '' 'SHOW 7\n'                                'ERR no such entry'
check zero      '' 'FILE 0 a\n'                              'ERR amount 1-1000000'
check big       '' 'FILE 2000000 a\n'                        'ERR amount 1-1000000'
check nonnum    '' 'FILE abc a\n'                            'ERR amount must be'
check longmemo  '' 'FILE 1 aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n' 'ERR amount 1-1000000'
deny  nopayref  '' 'FILE 1 a\nPAYOUT 1\n'                    'CS279{'
check quit      '' 'QUIT\n'                                  'OK bye'
exit $fail
