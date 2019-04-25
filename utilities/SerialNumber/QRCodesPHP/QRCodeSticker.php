<?php 
include('QRLibrary/qrlib.php');

	$CommandFolder = 'Commands\\';
	$DocRootPath = 'C:/xampp/htdocs/';
	$resdir = 'res/';
	function send_message($message) {
   echo $message;
    echo PHP_EOL;
      
    ob_flush();
    flush();
	} 
	
	function mergeQR($DstImg,$SrcImg,$SerialNum,$Dst_x,$Dst_y)
	{
	//	$DstImg = imagecreatefrompng($dstImgFileName);
	//	$QRImg = imagecreatefrompng($SrcImgFileName);
	//	$QRImg_Size = getimagesize($SrcImgFileName);
		$QR_Size = imagesx($DstImg)-2*$Dst_x;		
		$QRImgResize = imagecreatetruecolor($QR_Size,$QR_Size);
		imagecopyresized($QRImgResize,$SrcImg,0,0,0,0,$QR_Size,$QR_Size,imagesx($SrcImg),imagesy($SrcImg));	
		$ColorDstWhite = imagecolorallocate($DstImg,255,255,255);
		$ColorDstBlack = imagecolorallocate($DstImg,0,0,0);
		$ColorSrcWhite = imagecolorallocate($QRImgResize,255,255,255);
		$ColorSrcBlack = imagecolorallocate($QRImgResize,0,0,0);
		$imageText = imagecreatetruecolor(500,40);
		$text_color = imagecolorallocate( $imageText, 0, 0, 0 );
		$imageTxtBgColor=imagecolorallocate($imageText,255,255,255);
		imagefill($imageText,0,0,$imageTxtBgColor);
		imagettftext($imageText,30,0,20,40,$text_color,'impact.ttf',$SerialNum);
		/*
//find first dark pixel in QR Image that would be border we should ignore iterator_apply
		for($firstwidth = 0;$firstwidth<1200;$firstwidth++)
		{
			for($firstheight = 0;$firstheight<1200;$firstheight++)
			{
				$SrcPixColor = imagecolorat($QRImgResize,$firstwidth,$firstheight);
				if($SrcPixColor == $ColorSrcBlack)
					break;
			}
			if($SrcPixColor == $ColorSrcBlack)
					break;
		} */
		for($width = $Dst_x;$width < ($QR_Size+$Dst_x);$width++)
		{
			for($height = $Dst_y;$height < ($QR_Size+$Dst_y);$height++)
			{
				$DstPixColor = imagecolorat($DstImg,$width,$height);
				$SrcPixColor = imagecolorat($QRImgResize,$width-$Dst_x,$height-$Dst_y);
				//make all white pixels to transparent
			//	if($SrcPixColor == $ColorSrcWhite)
				//	imagesetpixel($QRImgResize,$width,$height,0x7f000000);

				if($DstPixColor == $ColorDstWhite)
				{
					/*
					if($SrcPixColor == $ColorSrcWhite)
						imagesetpixel($DstImg,$width,$height+600,$ColorDstWhite);
					elseif($SrcPixColor == $ColorSrcBlack)
						imagesetpixel($DstImg,$width,$height+600,$ColorDstBlack);
						*/
					if($SrcPixColor == $ColorSrcBlack)
					{
						imagesetpixel($DstImg,$width,$height,$ColorDstBlack);
					}
			//	echo $width,",",$height;
			//	echo $height;
			//	echo "<br>";
				}
				else
				{
				//	echo 'One white Pixel present';
	//				if(($width >= $firstwidth) AND ($width <= 1200-$firstwidth) AND ($height >= $firstheight) AND ($height <= 1200-$firstheight))
		//			{
						if($SrcPixColor == $ColorSrcWhite)
							imagesetpixel($DstImg,$width,$height,$ColorDstWhite);
			//		}
				}
			}
		}
		imagecopy($DstImg,$imageText,550,2030,0,0,500,40);
	//	imagedestroy($QRImg);
		imagedestroy($QRImgResize);
	//	return $DstImg;
	}
	send_message("Please Wait while processing your request...\n");
	
    // outputs image directly into browser, as PNG stream 
	$post = $_POST['qrText'];		//Read Post Data which is a JSON Object.
	$jsonObj = json_decode($post,true);		//create a JSON Object variable from Post Data	
	$stickerOriginal = $DocRootPath.$resdir.'sticker.jpg';		//File name of Original sticker file without QR Code with path
	$imgStickerQR = imagecreatefromjpeg($stickerOriginal);		//File object for Sticker on which QR code is overlayed.
	$QRFileName = $DocRootPath.$jsonObj['SerialNum'].'.png';	//File name for QR Image.	
	QRcode::png($post,$QRFileName,QR_ECLEVEL_H,1,1,true);
	$imgQR = imagecreatefrompng($QRFileName);		//Read QR Image.
	mergeQR($imgStickerQR,$imgQR,$jsonObj['SerialNum'],170,725);
//	$imgQRResize = imagecreatetruecolor(1200,1200);			//create a QR Image object resized for 2x2" on 600 dpi image.
//	imagecopyresized($imgQRResize,$imgQR,0,0,0,0,1200,1200,910,910);
//	imagecopymerge($imgStickerQR,$imgQRResize,0,600,0,0,1200,1200,50);	//copy QR image onto sticker image
	$QRStickerFileName = $DocRootPath.$jsonObj['SerialNum'].'StickerQR.png';
	imagepng($imgStickerQR,$QRStickerFileName);
	imagedestroy($imgStickerQR);
	imagedestroy($imgQR);
	/*
	$jsonArray = json_decode($post,true);
	$JsonObjCnt = count($jsonArray);
	$Dir = 'QRImages/';
	$LoaderDir = 'LoaderFiles/';
	$ConfigDir = 'ConfigFiles/';
	$path1 = 'C:/xampp/htdocs/';
	exec('mkdir ConfigFiles');
	exec('mkdir QRImages');
	
	for($totalcnt=0;$totalcnt<$JsonObjCnt;)
	{
		$imgPage = imagecreate(6300,9000);
		$pagebackground = imagecolorallocate( $imgPage, 255, 255, 255 );
		imagefill($imgPage,0,0,$pagebackground);
		for($pagecnt=0;$pagecnt<14;)
		{
			for($linecnt = 0;$linecnt<2;$linecnt++)
			{
				$imgcnt = $totalcnt+$pagecnt+$linecnt;
				if($imgcnt >= $JsonObjCnt)
					break;
				$filename = $Dir.$jsonArray[$imgcnt]['SerialNum'].'.png';
				QRcode::png(json_encode($jsonArray[$imgcnt]),$filename,QR_ECLEVEL_H,10,5,false);
				$imageRaw = imagecreatefrompng($filename);
				$imageNoText = imagecreate(900,900);
				$imagebgcolor = imagecolorallocate($imageNoText,255,255,255);
				imagefill($imageNoText,0,0,$imagebgcolor);
				imagecopyresized($imageNoText,$imageRaw,0,0,0,0,900,900,910,910);
				$imageText = imagecreatetruecolor(900,1050);
				$imageTxtBgColor=imagecolorallocate($imageText,255,255,255);
				imagefill($imageText,0,0,$imageTxtBgColor);
				imagecopy($imageText,$imageNoText,0,0,0,0,900,900);
				$text_color = imagecolorallocate( $imageText, 0, 0, 0 );
				imagettftext($imageText,85,0,100,970,$text_color,'impact.ttf',$jsonArray[$imgcnt]['SerialNum']);
			//	imagepng($imageText,$filename);	
				imagecopy($imgPage,$imageText,($linecnt*2700)+600,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagecopy($imgPage,$imageText,($linecnt*2700)+1500,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagecopy($imgPage,$imageText,($linecnt*2700)+2400,(($pagecnt/2*1050)+900),0,0,900,1050);
				imagedestroy($imageRaw);
				imagedestroy($imageNoText);
				imagedestroy($imageText);
				unlink($filename);
				$configfile = $ConfigDir.$jsonArray[$imgcnt]['SerialNum'].'.cfg';
				file_put_contents($configfile,json_encode($jsonArray[$imgcnt]));
				$GenLoader = $CommandFolder.'LoaderGen.exe '.$configfile;
				exec($GenLoader);
				echo "<br>";
				send_message("\nRunning file ".$jsonArray[$imgcnt]['SerialNum']);
			}
			$pagecnt = $pagecnt+2;
			if(($totalcnt+$pagecnt) >= $JsonObjCnt)
				break;
		}
		
		$totalcnt = $totalcnt+14;
		imagepng($imgPage,$Dir.'page'.intval($totalcnt/14).'.png');
		imagedestroy($imgPage);
	}
	exec('delete QRfiles.zip');
	$compress = $CommandFolder.'zip.exe -r QRfiles.zip configfiles qrimages';
//	$compressQr = 'c:\progra~1\winrar\rar.exe a QRfiles.rar qrimages';
	exec($compress);
//	exec($compressQr);	

	echo('done.');

	exec('rmdir /S /Q QRImages');
	exec('rmdir /S /Q ConfigFiles');
	$URL="QRCodeResult.html";
	echo "<script type='text/javascript'>document.location.href='{$URL}';</script>";
	echo '<meta http-equiv="refresh" content="0;url=' . $URL . '">';
	*/
?>


