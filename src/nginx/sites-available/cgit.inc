	location = /cgit-css { return 302 $request_uri/; }
	location /cgit-css/ {
		alias /usr/share/cgit/;
		expires 1d;
	}
	location = /cgit { return 302 $request_uri/; }
	location /cgit/ {
		location ~ /cgit/cgit\.(png|css)$ {
			root /usr/share/;
			expires 1d;
		}
		limit_req zone=one burst=15;
		gzip off;
		include fastcgi_params;
		fastcgi_param CGIT_CONFIG /etc/cgitrc;
		fastcgi_param SCRIPT_FILENAME /usr/lib/cgit/cgit.cgi;
		fastcgi_param PATH_INFO $fastcgi_path_info;
		fastcgi_split_path_info ^(/cgit)(/?.+)$;
		fastcgi_pass unix:/run/fcgiwrap.socket;
		# Downloading and Emacs project tar.z cgit dynamically
		# created file requires at least 3 minutes at 100% cpu
		# to create the xz compressed file.  Using gz is much
		# better.  gz has a slightly larger file than xz but
		# compresses in half the time using less cpu.  Use gz
		# if possible.  It completes in half the time.
		fastcgi_read_timeout 300s;
	}
